#pragma once
#include "ConsoleIO.hpp"
#include "CreateRoomRequest.hpp"
#include "PacketSender.hpp"
#include "PacketReceiver.hpp"
#include "PacketType.hpp"
#include "Room.hpp"
#include "Response.hpp"
#include <string>

enum class MemberMenuOption
{
    CREATE_ROOM = 1,
    JOIN_ROOM = 2,
    LIST_ONLINE_USERS = 3,
    REQUEST_SUBSCRIBER_ROLE = 4,
    LOGOUT = 5,
};

class MemberHandler
{
    int m_socketFd;

public:
    MemberHandler(int socketFd) : m_socketFd(socketFd)
    {
    }

    void HandleCreateRoom()
    {
        std::string strRoomName = ConsoleIO::GetString("Enter room name: ");
        CreateRoomRequest request;
        request.strRoomName = strRoomName;
        bool bIsSent = PacketSender::Send(m_socketFd, PacketType::CREATE_ROOM_REQUEST, request);
    }

    void HandleListRoom()
    {
        bool bIsSent = PacketSender::Send(m_socketFd, PacketType::LIST_ROOMS_REQUEST);
        CDataResponse<std::vector<Room>> response;
        bool bReceived = PacketReceiver::Receive<CDataResponse<std::vector<Room>>>(m_socketFd, PacketType::RESPONSE, response);
    }

    void HandleJoinRoom();
    void HandleListOnlineUsers();
    void HandleRequestSubscriberRole();
    void HandleLogout();
};
