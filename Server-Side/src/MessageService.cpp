#include "MessageService.hpp"
#include "MessageHistoryResponse.hpp"
#include "PacketType.hpp"
#include "PacketSender.hpp"
#include "SendMessageResponse.hpp"
#include <algorithm>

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
    auto roomMembers = m_authService.GetRoomMembers(roomId);

    if (roomMembers.m_eResponseType != RESPONSE_STATUS::RS_SUCCESS)
    {
        return;
    }

    for (const std::string &strMember : roomMembers.m_data)
    {
        auto socketResponse = m_sessionManager.GetSocketByUsername(strMember);
        if (socketResponse.m_eResponseType == RESPONSE_STATUS::RS_SUCCESS)
        {
            SendMessage(socketResponse.m_data, roomId, username, message);
        }
    }
}

void MessageService::GetMessageHistory(int socketId, uint16_t roomId, uint16_t startSequence, uint8_t pageSize, MESSAGE_HISTORY_DIRECTION eDirection)
{
    MessageHistoryResponse response;
    auto it = m_roomMessages.find(roomId);

    if (it != m_roomMessages.end())
    {
        const std::vector<ChatMessage> &messages = it->second;
        const size_t nTotal = messages.size();
        const size_t nPageSize = (pageSize == 0) ? nTotal : static_cast<size_t>(pageSize);

        size_t nStartIdx = 0;
        size_t nEndIdx = 0;

        switch (eDirection)
        {
        case MESSAGE_HISTORY_DIRECTION::MHD_NEXT:
            nStartIdx = std::min<size_t>(startSequence, nTotal);
            nEndIdx = std::min(nStartIdx + nPageSize, nTotal);
            break;

        case MESSAGE_HISTORY_DIRECTION::MHD_PREVIOUS:
            nEndIdx = (startSequence > 0) ? static_cast<size_t>(startSequence - 1) : 0;
            nStartIdx = (nEndIdx > nPageSize) ? (nEndIdx - nPageSize) : 0;
            break;

        case MESSAGE_HISTORY_DIRECTION::MHD_RECENT:
        default:
            nEndIdx = nTotal;
            nStartIdx = (nTotal > nPageSize) ? (nTotal - nPageSize) : 0;
            break;
        }

        for (size_t i = nStartIdx; i < nEndIdx; ++i)
        {
            response.messages.push_back(messages[i]);
        }
    }

    PacketSender::Send(socketId, PacketType::SEND_MESSAGE_HISTORY_RESPONSE, response);
}