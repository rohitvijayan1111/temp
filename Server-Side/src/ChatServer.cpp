#include "ChatServer.hpp"
#include "AuthRequest.hpp"
#include "GetMessageHistoryRequest.hpp"
#include "PacketSerializer.hpp"
#include "PacketType.hpp"
#include "ConsoleIO.hpp"
#include "SendMessageRequest.hpp"
#include <arpa/inet.h>
#include <fcntl.h>
#include <iostream>
#include <netinet/in.h>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <unistd.h>

void CChatServer::Start()
{
    m_listenSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (m_listenSocket < 0)
    {
        ConsoleIO::PrintMessage("Failed to create socket", RESPONSE_STATUS::RS_FAILURE);
        return;
    }

    int option = 1;
    setsockopt(m_listenSocket, SOL_SOCKET, SO_REUSEADDR, &option, sizeof(option));

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(m_port);

    if (bind(m_listenSocket, reinterpret_cast<sockaddr *>(&serverAddr), sizeof(serverAddr)) < 0)
    {
        ConsoleIO::PrintMessage("Failed to bind socket", RESPONSE_STATUS::RS_FAILURE);
        close(m_listenSocket);
        m_listenSocket = -1;
        return;
    }

    if (listen(m_listenSocket, SOMAXCONN) < 0)
    {
        ConsoleIO::PrintMessage("Failed to listen on socket", RESPONSE_STATUS::RS_FAILURE);
        close(m_listenSocket);
        m_listenSocket = -1;
        return;
    }

    m_IsRunning = true;
    m_epollManager.Initialize();
    m_epollManager.AddSocket(m_listenSocket);
    m_threadPool.Start();

    std::cout << "Server listening on port " << m_port << std::endl;
}

void CChatServer::Run()
{
    while (m_IsRunning)
    {
        std::vector<SocketEvent> events = m_epollManager.Wait();
        for (const SocketEvent &event : events)
        {
            if (event.socketFd == m_listenSocket)
            {
                AcceptConnection();
            }
            else if (event.events & (EPOLLHUP | EPOLLERR))
            {
                HandleDisconnect(event.socketFd);
            }
            else if (event.events & EPOLLIN)
            {
                HandleIncomingPacket(event.socketFd);
            }
        }
    }
}

void CChatServer::AcceptConnection()
{
    sockaddr_in clientAddr{};
    socklen_t clientLen = sizeof(clientAddr);

    int clientSocket = accept(m_listenSocket, reinterpret_cast<sockaddr *>(&clientAddr), &clientLen);
    if (clientSocket < 0)
    {
        perror("accept");
        return;
    }

    int flags = fcntl(clientSocket, F_GETFL, 0);
    fcntl(clientSocket, F_SETFL, flags | O_NONBLOCK);
    m_epollManager.AddSocket(clientSocket);

    std::cout << "Client connected" << std::endl;
}

void CChatServer::Shutdown()
{
    m_IsRunning = false;

    auto onlineUsersResponse = m_sessionManager.GetOnlineUsers();
    if (onlineUsersResponse.m_eResponseType == RESPONSE_STATUS::RS_SUCCESS)
    {
        for (const std::string &username : onlineUsersResponse.m_data)
        {
            auto socketResponse = m_sessionManager.GetSocketByUsername(username);
            if (socketResponse.m_eResponseType == RESPONSE_STATUS::RS_SUCCESS)
            {
                close(socketResponse.m_data);
            }
        }
    }

    m_threadPool.Stop();
    m_epollManager.Shutdown();

    if (m_listenSocket >= 0)
    {
        close(m_listenSocket);
        m_listenSocket = -1;
    }
}

void CChatServer::HandleDisconnect(int socketFd)
{
    close(socketFd);
    m_epollManager.RemoveSocket(socketFd);
    m_sessionManager.RemoveSessionBySocketId(socketFd);
}

void CChatServer::HandleIncomingPacket(int socketFd)
{
    Packet packet;
    if (!PacketSerializer::ReceivePacket(socketFd, packet))
    {
        HandleDisconnect(socketFd);
        return;
    }

    m_requestDispatcher.RouteRequest(static_cast<PacketType>(packet.header.payloadType), socketFd, packet.payload);
}