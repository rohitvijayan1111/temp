#include "MessageService.hpp"
#include "MessageHistoryResponse.hpp"
#include "PacketType.hpp"
#include "PacketSender.hpp"
#include "SendMessageResponse.hpp"

void MessageService::SaveMessage(uint16_t roomId, const std::string &username, const std::string &message)
{
    ChatMessage chatMessage;
    chatMessage.username = username;
    chatMessage.message = message;

    auto &messages = m_roomMessages[roomId];
    chatMessage.sequenceNumber = messages.size() + 1;
    messages.push_back(chatMessage);
}

void MessageService::SendMessage(int socketId, uint16_t roomId, const std::string &username, const std::string &message)
{
    SendMessageResponse response;
    response.roomId = roomId;
    response.username = username;
    response.message = message;
    PacketSender::Send(socketId, SEND_MESSAGE_RESPONSE, response);
}

void MessageService::SaveAndBroadcastMessageForOnlineUsers(uint16_t roomId, const std::string &username, const std::string &message)
{
    SaveMessage(roomId, username, message);
    auto onlineUsers = m_sessionManager.GetOnlineUsers();

    if (onlineUsers.m_eResponseType != RESPONSE_STATUS::RS_SUCCESS)
    {
        return;
    }

    for (const std::string &onlineUsername : onlineUsers.m_data)
    {
        auto socketResponse = m_sessionManager.GetSocketByUsername(onlineUsername);
        if (socketResponse.m_eResponseType == RESPONSE_STATUS::RS_SUCCESS)
        {
            SendMessage(socketResponse.m_data, roomId, username, message);
        }
    }
}

void MessageService::GetMessageHistory(int socketId, uint16_t roomId, uint16_t startSequence, uint8_t pageSize)
{
    MessageHistoryResponse response;
    auto it = m_roomMessages.find(roomId);

    if (it == m_roomMessages.end())
    {
        return;
    }

    for (const auto &msg : it->second)
    {
        if (msg.sequenceNumber >= startSequence && (pageSize == 0 || response.messages.size() < pageSize))
        {
            response.messages.push_back(msg);
        }
    }

    PacketSender::Send(socketId, PacketType::SEND_MESSAGE_HISTORY_RESPONSE, response);
}