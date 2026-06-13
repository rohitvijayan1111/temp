#include "ClientApp.hpp"
#include "ConsoleIO.hpp"
#include "AuthRequest.hpp"
#include "MemberHandler.hpp"
#include "RootAdminHandler.hpp"
#include "PacketSender.hpp"
#include "AuthResponse.hpp"
#include "PacketType.hpp"
#include "PacketReceiver.hpp"
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <array>

ClientApp::ClientApp()
{
    m_socketFd = socket(AF_INET, SOCK_STREAM, 0);
}

ClientApp::~ClientApp()
{
    Shutdown();
}

void ClientApp::Run()
{
    if (!Connect())
    {
        ConsoleIO::PrintMessage("Could not connect to server.", RESPONSE_STATUS::RS_FAILURE);
        return;
    }

    if (!Authenticate())
    {
        ConsoleIO::PrintMessage("Authentication failed.", RESPONSE_STATUS::RS_FAILURE);
        return;
    }

    ShowMenu();
}
bool ClientApp::Connect()
{
    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    int result = connect(m_socketFd, reinterpret_cast<sockaddr *>(&serverAddr), sizeof(serverAddr));
    if (result < 0)
    {
        ConsoleIO::PrintMessage("Failed to connect.", RESPONSE_STATUS::RS_FAILURE);
        return false;
    }

    return true;
}

bool ClientApp::Authenticate()
{
    int authChoice = ConsoleIO::GetInteger(
        "Choose action (1=Signup, 2=Signin): ",
        [](int choice)
        { return choice == 1 || choice == 2; },
        "Please enter 1 or 2.");

    AuthRequest request;
    request.username = ConsoleIO::GetString("Enter username: ");
    request.password = ConsoleIO::GetString("Enter password: ");
    request.action = authChoice == 1 ? AuthAction::SIGNUP : AuthAction::SIGNIN;

    bool bIsSent = PacketSender::Send(m_socketFd, AUTH_REQUEST, request);

    if (bIsSent)
    {
        AuthResponse response;
        bool bReceived = PacketReceiver::Receive<AuthResponse>(m_socketFd, AUTH_RESPONSE, response);
        if (bReceived)
        {
            ConsoleIO::PrintMessage(response.message, response.bIsAuthenticated ? RESPONSE_STATUS::RS_SUCCESS : RESPONSE_STATUS::RS_FAILURE);
            m_userRole = response.eUserRole;
            return response.bIsAuthenticated;
        }
    }

    return false;
}

void ClientApp::HandleMemberMenu()
{
    MemberHandler memberHandler(m_socketFd);

    while(true)
    {
        int nChoice = ConsoleIO::GetMenuChoice(g_arrMemberMenuOptions);
        MemberMenuOption option = static_cast<MemberMenuOption>(nChoice);
        switch(option)
        {
            case MemberMenuOption::CREATE_ROOM:
                memberHandler.HandleCreateRoom();
                break;

            case MemberMenuOption::JOIN_ROOM:
                memberHandler.HandleJoinRoom();
                break;

            case MemberMenuOption::LIST_ONLINE_USERS:
                memberHandler.HandleListOnlineUsers();
                break;

            case MemberMenuOption::REQUEST_SUBSCRIBER_ROLE:
                memberHandler.HandleRequestSubscriberRole();
                break;

            case MemberMenuOption::LOGOUT:
                memberHandler.HandleLogout();
                return;

            default:
                ConsoleIO::PrintMessage("Option not implemented yet.", RESPONSE_STATUS::RS_INFO);
                break;
        }
    }
}

void ClientApp::HandleSubscriberMenu()
{
    MemberHandler memberHandler(m_socketFd);

    while (true)
    {
        int nChoice = ConsoleIO::GetMenuChoice(g_arrSubscriberMenuOptions);
        SubscriberMenuOption option = static_cast<SubscriberMenuOption>(nChoice);
        switch (option)
        {
            case SubscriberMenuOption::CREATE_ROOM:
                memberHandler.HandleCreateRoom();
                break;

            case SubscriberMenuOption::JOIN_ROOM:
                memberHandler.HandleJoinRoom();
                break;

            case SubscriberMenuOption::LIST_ONLINE_USERS:
                memberHandler.HandleListOnlineUsers();
                break;

            case SubscriberMenuOption::LOGOUT:
                memberHandler.HandleLogout();
                return;

            default:
                ConsoleIO::PrintMessage("Option not implemented yet.", RESPONSE_STATUS::RS_INFO);
                break;
        }
    }
}

void ClientApp::HandleRootAdminMenu()
{
    RootAdminHandler rootAdminHandler(m_socketFd);

    while (true)
    {
        int nChoice = ConsoleIO::GetMenuChoice(g_arrRootAdminMenuOptions);
        RootAdminOption option = static_cast<RootAdminOption>(nChoice);
        switch (option)
        {
            case RootAdminOption::VIEW_SUBSCRIBER_REQUESTS:
                rootAdminHandler.HandleViewSubscriberRequests();
                break;

            case RootAdminOption::APPROVE_SUBSCRIBER_REQUEST:
                rootAdminHandler.HandleApproveSubscriberRequest();
                break;

            case RootAdminOption::LOGOUT:
                PacketSender::Send(m_socketFd, PacketType::LOGOUT_REQUEST);
                return;

            default:
                ConsoleIO::PrintMessage("Option not implemented yet.", RESPONSE_STATUS::RS_INFO);
                break;
        }
    }
}

void ClientApp::Shutdown()
{
    if (m_socketFd >= 0)
    {
        close(m_socketFd);
        m_socketFd = -1;
    }
}

void ClientApp::ShowMenu()
{
    switch (m_userRole)
    {
    case USER_ROLE::MEMBER:
        HandleMemberMenu();
        break;
    case USER_ROLE::SUBSCRIBER:
        HandleSubscriberMenu();
        break;
    case USER_ROLE::ROOT_ADMIN:
        HandleRootAdminMenu();
        break;
    }
}