#include "MemberHandler.hpp"
#include "JoinRoomRequest.hpp"
#include "MessageHistoryResponse.hpp"
#include "PacketSerializer.hpp"
#include "SendMessageRequest.hpp"
#include "SendMessageResponse.hpp"
#include "ValidationFunctions.hpp"
#include <atomic>
#include <poll.h>
#include <string>
#include <thread>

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
        {"Msg no", "User", "Message"},
        vecMessages,
        [](const ChatMessage &message)
        {
            return std::vector<std::string>{std::to_string(message.sequenceNumber), message.username, message.message};
        });
}

void MemberHandler::RequestMessageHistory(uint16_t nRoomId, uint16_t nStartSequence, MESSAGE_HISTORY_DIRECTION eDirection, uint16_t &nMinSequence, uint16_t &nMaxSequence, RoomPacketQueue &queue)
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
    if (!queue.Receive<MessageHistoryResponse>(PacketType::SEND_MESSAGE_HISTORY_RESPONSE, response))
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

    RoomPacketQueue queue;
    std::atomic<bool> running{true};
    std::mutex printMutex;

    std::thread listener([this, &queue, &running, &printMutex]()
    {
        while (running.load())
        {
            pollfd pfd{m_socketFd, POLLIN, 0};
            int nPollResult = poll(&pfd, 1, 200);

            if (nPollResult < 0)
            {
                running = false;
                queue.Close();
                break;
            }

            if (nPollResult == 0 || !(pfd.revents & POLLIN))
            {
                continue;
            }

            Packet packet;
            if (!PacketSerializer::ReceivePacket(m_socketFd, packet))
            {
                running = false;
                queue.Close();
                break;
            }

            if (packet.header.payloadType == PacketType::BROADCAST_MESSAGE)
            {
                BinaryReader reader(packet.payload);
                SendMessageResponse broadcast = SendMessageResponse::Deserialize(reader);

                std::lock_guard<std::mutex> lock(printMutex);
                ConsoleIO::PrintMessage(broadcast.username + ": " + broadcast.message, RESPONSE_STATUS::RS_INFO);
            }
            else
            {
                queue.Push(std::move(packet));
            }
        }
    });

    RequestMessageHistory(nRoomId, 0, MESSAGE_HISTORY_DIRECTION::RECENT, nMinSequence, nMaxSequence, queue);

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

            RequestMessageHistory(nRoomId, nMinSequence, MESSAGE_HISTORY_DIRECTION::PREVIOUS, nMinSequence, nMaxSequence, queue);
            break;

        case RoomMenuOption::VIEW_NEXT_MESSAGES:
            RequestMessageHistory(nRoomId, nMaxSequence, MESSAGE_HISTORY_DIRECTION::NEXT, nMinSequence, nMaxSequence, queue);
            break;

        case RoomMenuOption::SEND_MESSAGE:
        {
            std::string strMessage = ConsoleIO::GetString("Enter message: ");

            SendMessageRequest request;
            request.message = strMessage;
            if (!PacketSender::Send(m_socketFd, PacketType::SEND_MESSAGE_REQUEST, request))
            {
                ConsoleIO::PrintMessage("Failed to send message.", RESPONSE_STATUS::RS_FAILURE);
            }

            break;
        }

        case RoomMenuOption::LEAVE_ROOM:
            running = false;
            queue.Close();
            listener.join();
            PacketSender::Send(m_socketFd, PacketType::LEAVE_ROOM_REQUEST);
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
