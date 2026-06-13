#pragma once
#include "ChatMessage.hpp"
#include "SessionManager.hpp"
#include <string>
#include <unordered_map>
#include <vector>

class MessageService
{
    SessionManager &m_sessionManager;
    std::unordered_map<uint16_t, std::vector<ChatMessage>> m_roomMessages;
    void SaveMessage(uint16_t roomId, const std::string &username, const std::string &message);

public:
    MessageService(SessionManager &sessionManager) : m_sessionManager(sessionManager)
    {
    }

    void SaveAndBroadcastMessageForOnlineUsers(uint16_t roomId, const std::string &username, const std::string &message);
    void SendMessage(int socketId, uint16_t roomId, const std::string &username, const std::string &message);
    void GetMessageHistory(int socketId, uint16_t roomId, uint16_t startSequence, uint8_t pageSize);
};