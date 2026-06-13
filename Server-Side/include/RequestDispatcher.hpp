#pragma once
#include "PacketType.hpp"
#include "AuthService.hpp"
#include "AuthRequest.hpp"
#include "BinaryReader.hpp"
#include "RoomService.hpp"
#include "MessageService.hpp"
#include <mutex>

class RequestDispatcher
{
    MessageService &m_messageService;
    AuthService &m_authService;
    RoomService &m_roomService;
    SessionManager &m_sessionManager;
    std::mutex m_dispatchMutex;

public:
    RequestDispatcher(MessageService &messageService, AuthService &authService, SessionManager &sessionManager, RoomService &roomService);
    void RouteRequest(PacketType packetType, int socketId, const std::vector<uint8_t> &payload);
};