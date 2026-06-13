#include "MemberHandler.hpp"
#include "JoinRoomRequest.hpp"
#include "MessageHistoryResponse.hpp"
#include "SendMessageRequest.hpp"
#include "SendMessageResponse.hpp"
#include "ValidationFunctions.hpp"
#include <string>

std::vector<Room> MemberHandler::HandleListRoom()
{
    if (!PacketSender::Send(m_socketFd, PacketType::LIST_ROOMS_REQUEST))
    {
        ConsoleIO::PrintMessage("Failed to request room list.", RESPONSE_STATUS::RS_FAILURE);
        return {};
    }

    CDataResponse<std::vector<Room>> response;
    if (!PacketReceiver::Receive<CDataResponse<std::vector<Room>>>(m_socketFd, PacketType::RESPONSE, response))
    {
        ConsoleIO::PrintMessage("Failed to receive room list.", RESPONSE_STATUS::RS_FAILURE);
        return {};
    }

    if (response.m_data.empty())
    {
        ConsoleIO::PrintMessage("No rooms available.", RESPONSE_STATUS::RS_INFO);
        return {};
    }

    ConsoleIO::PrintTable<Room>(
        {"Room ID", "Room Name", "Owner"},
        response.m_data,
        [](const Room &room)
        {
            return std::vector<std::string>{std::to_string(room.m_nRoomId), room.m_strRoomName, room.m_strOwnerName};
        });

    return response.m_data;
}

void MemberHandler::PrintMessages(const std::vector<ChatMessage> &vecMessages)
{
    if (vecMessages.empty())
    {
        ConsoleIO::PrintMessage("No messages to display.", RESPONSE_STATUS::RS_INFO);
        return;
    }

    ConsoleIO::PrintTable<ChatMessage>(
        {"Seq", "User", "Message"},
        vecMessages,
        [](const ChatMessage &message)
        {
            return std::vector<std::string>{std::to_string(message.sequenceNumber), message.username, message.message};
        });
}

void MemberHandler::RequestMessageHistory(uint16_t nRoomId, uint16_t nStartSequence, MESSAGE_HISTORY_DIRECTION eDirection, uint16_t &nMinSequence, uint16_t &nMaxSequence)
{
    GetMessageHistoryRequest request;
    request.roomId = nRoomId;
    request.startSequence = nStartSequence;
    request.pageSize = 5;
    request.eDirection = eDirection;

    if (!PacketSender::Send(m_socketFd, PacketType::REQUEST_MESSAGE_HISTORY, request))
    {
        ConsoleIO::PrintMessage("Failed to request message history.", RESPONSE_STATUS::RS_FAILURE);
        return;
    }

    MessageHistoryResponse response;
    if (!PacketReceiver::Receive<MessageHistoryResponse>(m_socketFd, PacketType::SEND_MESSAGE_HISTORY_RESPONSE, response))
    {
        ConsoleIO::PrintMessage("Failed to receive message history.", RESPONSE_STATUS::RS_FAILURE);
        return;
    }

    if (response.messages.empty())
    {
        ConsoleIO::PrintMessage("No messages to display.", RESPONSE_STATUS::RS_INFO);
        return;
    }

    nMinSequence = static_cast<uint16_t>(response.messages.front().sequenceNumber);
    nMaxSequence = static_cast<uint16_t>(response.messages.back().sequenceNumber);

    PrintMessages(response.messages);
}

void MemberHandler::HandleRoomSession(uint16_t nRoomId)
{
    uint16_t nMinSequence = 0;
    uint16_t nMaxSequence = 0;

    RequestMessageHistory(nRoomId, 0, MESSAGE_HISTORY_DIRECTION::MHD_RECENT, nMinSequence, nMaxSequence);

    while (true)
    {
        int nChoice = ConsoleIO::GetMenuChoice(g_arrRoomMenuOptions);
        RoomMenuOption eOption = static_cast<RoomMenuOption>(nChoice);

        switch (eOption)
        {
        case RoomMenuOption::VIEW_PREVIOUS_MESSAGES:
            if (nMinSequence <= 1)
            {
                ConsoleIO::PrintMessage("No earlier messages.", RESPONSE_STATUS::RS_INFO);
                break;
            }

            RequestMessageHistory(nRoomId, nMinSequence, MESSAGE_HISTORY_DIRECTION::MHD_PREVIOUS, nMinSequence, nMaxSequence);
            break;

        case RoomMenuOption::VIEW_NEXT_MESSAGES:
            RequestMessageHistory(nRoomId, nMaxSequence, MESSAGE_HISTORY_DIRECTION::MHD_NEXT, nMinSequence, nMaxSequence);
            break;

        case RoomMenuOption::SEND_MESSAGE:
        {
            std::string strMessage = ConsoleIO::GetString("Enter message: ");

            SendMessageRequest request;
            request.message = strMessage;
            if (PacketSender::Send(m_socketFd, PacketType::SEND_MESSAGE_REQUEST, request))
            {
                SendMessageResponse response;
                if (PacketReceiver::Receive<SendMessageResponse>(m_socketFd, PacketType::SEND_MESSAGE_RESPONSE, response))
                {
                    ConsoleIO::PrintMessage(response.username + ": " + response.message, RESPONSE_STATUS::RS_INFO);
                }
            }

            break;
        }

        case RoomMenuOption::LEAVE_ROOM:
            return;
        }
    }
}

void MemberHandler::HandleJoinRoom()
{
    std::vector<Room> vecRooms = HandleListRoom();
    if (vecRooms.empty())
    {
        return;
    }

    uint16_t nRoomId = static_cast<uint16_t>(ConsoleIO::GetInteger("Enter room ID to join: ", IsPositiveNumber, "Please enter a valid room ID."));

    JoinRoomRequest request;
    request.nRoomId = nRoomId;
    if (!PacketSender::Send(m_socketFd, PacketType::JOIN_ROOM_REQUEST, request))
    {
        ConsoleIO::PrintMessage("Failed to send join room request.", RESPONSE_STATUS::RS_FAILURE);
        return;
    }

    CResponse response;
    if (!PacketReceiver::Receive<CResponse>(m_socketFd, PacketType::RESPONSE, response))
    {
        ConsoleIO::PrintMessage("Failed to join room.", RESPONSE_STATUS::RS_FAILURE);
        return;
    }

    ConsoleIO::PrintMessage(response.GetFullMessage(), response.m_eResponseType);
    if (response.m_eResponseType != RESPONSE_STATUS::RS_SUCCESS)
    {
        return;
    }

    HandleRoomSession(nRoomId);
}

void MemberHandler::HandleListOnlineUsers()
{
    if (!PacketSender::Send(m_socketFd, PacketType::GET_ONLINE_USERS))
    {
        ConsoleIO::PrintMessage("Failed to request online users.", RESPONSE_STATUS::RS_FAILURE);
        return;
    }

    CDataResponse<std::vector<std::string>> response;
    if (!PacketReceiver::Receive<CDataResponse<std::vector<std::string>>>(m_socketFd, PacketType::RESPONSE, response))
    {
        ConsoleIO::PrintMessage("Failed to receive online users.", RESPONSE_STATUS::RS_FAILURE);
        return;
    }

    if (response.m_data.empty())
    {
        ConsoleIO::PrintMessage("No users online.", RESPONSE_STATUS::RS_INFO);
        return;
    }

    ConsoleIO::PrintTable<std::string>(
        {"Username"},
        response.m_data,
        [](const std::string &strUsername)
        {
            return std::vector<std::string>{strUsername};
        });
}

void MemberHandler::HandleRequestSubscriberRole()
{
    if (!PacketSender::Send(m_socketFd, PacketType::REQUEST_SUBSCRIBER_ROLE))
    {
        ConsoleIO::PrintMessage("Failed to send subscriber role request.", RESPONSE_STATUS::RS_FAILURE);
        return;
    }

    CResponse response;
    if (!PacketReceiver::Receive<CResponse>(m_socketFd, PacketType::RESPONSE, response))
    {
        ConsoleIO::PrintMessage("Failed to receive response.", RESPONSE_STATUS::RS_FAILURE);
        return;
    }

    ConsoleIO::PrintMessage(response.GetFullMessage(), response.m_eResponseType);
}

void MemberHandler::HandleLogout()
{
    PacketSender::Send(m_socketFd, PacketType::LOGOUT_REQUEST);
}
