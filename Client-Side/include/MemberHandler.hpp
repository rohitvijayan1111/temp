#pragma once
#include "ChatMessage.hpp"
#include "ConsoleIO.hpp"
#include "CreateRoomRequest.hpp"
#include "GetMessageHistoryRequest.hpp"
#include "PacketSender.hpp"
#include "PacketReceiver.hpp"
#include "PacketType.hpp"
#include "Room.hpp"
#include "Response.hpp"
#include <array>
#include <string>
#include <vector>

enum class RoomMenuOption
{
    VIEW_PREVIOUS_MESSAGES = 1,
    VIEW_NEXT_MESSAGES = 2,
    SEND_MESSAGE = 3,
    LEAVE_ROOM = 4,
};

const std::array<std::string, 4> g_arrRoomMenuOptions = {
    "View Previous 5 Messages",
    "View Next 5 Messages",
    "Send Message",
    "Leave Room"};

class MemberHandler
{
    int m_socketFd;
    void PrintMessages(const std::vector<ChatMessage> &vecMessages);
    void RequestMessageHistory(uint16_t nRoomId, uint16_t nStartSequence, MESSAGE_HISTORY_DIRECTION eDirection, uint16_t &nMinSequence, uint16_t &nMaxSequence);
    void HandleRoomSession(uint16_t nRoomId);

    void PrintMessages(const std::vector<ChatMessage> &vecMessages);
    void RequestMessageHistory(uint16_t nRoomId, uint16_t nStartSequence, MESSAGE_HISTORY_DIRECTION eDirection, uint16_t &nMinSequence, uint16_t &nMaxSequence);
    void HandleRoomSession(uint16_t nRoomId);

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

    std::vector<Room> HandleListRoom();
    void HandleJoinRoom();
    void HandleListOnlineUsers();
    void HandleRequestSubscriberRole();
    void HandleLogout();
};
