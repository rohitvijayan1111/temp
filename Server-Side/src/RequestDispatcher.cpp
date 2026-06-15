#include "RequestDispatcher.hpp"
#include "ApproveSubscriberRequest.hpp"
#include "AuthResponse.hpp"
#include "PacketSender.hpp"
#include "CreateRoomRequest.hpp"
#include "GetMessageHistoryRequest.hpp"
#include "JoinRoomRequest.hpp"
#include "Response.hpp"
#include "SendMessageRequest.hpp"
#include "UserRole.hpp"
#include "ApproveSubscriberRequest.hpp"
#include "GetMessageHistoryRequest.hpp"
#include "JoinRoomRequest.hpp"
#include "ConsoleIO.hpp"
#include "SendMessageRequest.hpp"

RequestDispatcher::RequestDispatcher(MessageService &messageService, AuthService &authService, SessionManager &sessionManager, RoomService &roomService)
    : m_messageService(messageService), m_authService(authService), m_sessionManager(sessionManager), m_roomService(roomService)
{
}

void RequestDispatcher::RouteRequest(PacketType packetType, int socketId, const std::vector<uint8_t> &payload)
{
    std::lock_guard<std::mutex> lock(m_dispatchMutex);

    switch (packetType)
    {
    case PacketType::AUTH_REQUEST:
    {
        BinaryReader reader(payload);
        AuthRequest authRequest = AuthRequest::Deserialize(reader);
        AuthResponse response;
        response.nUserId = 0;
        response.eUserRole = USER_ROLE::MEMBER;
        response.bIsAuthenticated = 0;
        response.message = "Authentication failed";

        if (authRequest.action == AuthAction::SIGNUP)
        {
            CResponse signupResult = m_authService.Signup(authRequest.username, authRequest.password);
            response.bIsAuthenticated = signupResult.m_eResponseType == RESPONSE_STATUS::RS_SUCCESS ? 1 : 0;
            response.message = signupResult.m_strMessage;
        }
        else if (authRequest.action == AuthAction::SIGNIN)
        {
            CDataResponse<UserInfo> signinResult = m_authService.Signin(authRequest.username, authRequest.password);
            response.bIsAuthenticated = signinResult.m_eResponseType == RESPONSE_STATUS::RS_SUCCESS ? 1 : 0;
            response.message = signinResult.m_strMessage;

            if (signinResult.m_eResponseType == RESPONSE_STATUS::RS_SUCCESS)
            {
                response.eUserRole = signinResult.m_data.m_eRole;
                m_sessionManager.AddSession(authRequest.username, socketId);
            }
        }

        PacketSender::Send(socketId, PacketType::AUTH_RESPONSE, response);
        break;
    }

    case PacketType::CREATE_ROOM_REQUEST:
    {
        BinaryReader reader(payload);
        CreateRoomRequest request = CreateRoomRequest::Deserialize(reader);
        CResponse response = m_roomService.CreateRoom(request.strRoomName, request.strUserName);
        PacketSender::Send(socketId, PacketType::RESPONSE, response);
        break;
    }

    case PacketType::LIST_ROOMS_REQUEST:
    {
        CDataResponse<std::vector<Room>> response = m_roomService.GetAllRooms();
        PacketSender::Send(socketId, PacketType::RESPONSE, response);
        break;
    }

    case PacketType::JOIN_ROOM_REQUEST:
    {
        BinaryReader reader(payload);
        JoinRoomRequest request = JoinRoomRequest::Deserialize(reader);

        CDataResponse<Room> roomResponse = m_roomService.GetRoom(request.nRoomId);
        if (roomResponse.m_eResponseType != RESPONSE_STATUS::RS_SUCCESS)
        {
            PacketSender::Send(socketId, PacketType::RESPONSE, CResponse(RESPONSE_STATUS::RS_FAILURE, "Room not found"));
            break;
        }

        CDataResponse<std::string> usernameResponse = m_sessionManager.GetUsernameBySocketId(socketId);
        if (usernameResponse.m_eResponseType != RESPONSE_STATUS::RS_SUCCESS)
        {
            PacketSender::Send(socketId, PacketType::RESPONSE, CResponse(RESPONSE_STATUS::RS_FAILURE, "Session not found"));
            break;
        }

        m_authService.JoinRoom(usernameResponse.m_data, request.nRoomId);
        m_sessionManager.SetActiveRoom(socketId, request.nRoomId);

        PacketSender::Send(socketId, PacketType::RESPONSE, CResponse(RESPONSE_STATUS::RS_SUCCESS, "Joined room successfully"));
        break;
    }

    case PacketType::LEAVE_ROOM_REQUEST:
    {
        m_sessionManager.SetActiveRoom(socketId, 0);
        break;
    }

    case PacketType::REQUEST_MESSAGE_HISTORY:
    {
        BinaryReader reader(payload);
        GetMessageHistoryRequest request = GetMessageHistoryRequest::Deserialize(reader);
        m_messageService.GetMessageHistory(socketId, request.roomId, request.startSequence, request.pageSize, request.eDirection);
        break;
    }

    case PacketType::SEND_MESSAGE_REQUEST:
    {
        BinaryReader reader(payload);
        SendMessageRequest request = SendMessageRequest::Deserialize(reader);

        CDataResponse<std::string> usernameResponse = m_sessionManager.GetUsernameBySocketId(socketId);
        CDataResponse<uint16_t> roomResponse = m_sessionManager.GetActiveRoomBySocketId(socketId);

        if (usernameResponse.m_eResponseType == RESPONSE_STATUS::RS_SUCCESS && roomResponse.m_eResponseType == RESPONSE_STATUS::RS_SUCCESS)
        {
            m_messageService.SaveAndBroadcastMessageForOnlineUsers(roomResponse.m_data, usernameResponse.m_data, request.message);
        }

        break;
    }

    case PacketType::GET_ONLINE_USERS:
    {
        CDataResponse<std::vector<std::string>> response = m_sessionManager.GetOnlineUsers();
        PacketSender::Send(socketId, PacketType::RESPONSE, response);
        break;
    }

    case PacketType::REQUEST_SUBSCRIBER_ROLE:
    {
        CDataResponse<std::string> usernameResponse = m_sessionManager.GetUsernameBySocketId(socketId);
        CResponse response = (usernameResponse.m_eResponseType == RESPONSE_STATUS::RS_SUCCESS)
                                 ? m_authService.RequestSubscriberRole(usernameResponse.m_data)
                                 : CResponse(RESPONSE_STATUS::RS_FAILURE, "Session not found");
        PacketSender::Send(socketId, PacketType::RESPONSE, response);
        break;
    }

    case PacketType::GET_SUBSCRIBER_REQUESTS:
    {
        CDataResponse<std::vector<std::string>> response = m_authService.GetSubscriberRequests();
        PacketSender::Send(socketId, PacketType::RESPONSE, response);
        break;
    }

    case PacketType::APPROVE_SUBSCRIBER_REQUEST:
    {
        BinaryReader reader(payload);
        ApproveSubscriberRequest request = ApproveSubscriberRequest::Deserialize(reader);
        CResponse response = m_authService.UpgradeUserToSubscriber(request.strUserName);
        PacketSender::Send(socketId, PacketType::RESPONSE, response);
        break;
    }

    default:
    ConsoleIO::PrintMessage("Unknown packet received. packet dropped", RESPONSE_STATUS::RS_FAILURE);
    break;
    }
}
