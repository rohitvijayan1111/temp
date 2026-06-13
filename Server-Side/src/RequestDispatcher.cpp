#include "RequestDispatcher.hpp"
#include "AuthResponse.hpp"
#include "PacketSender.hpp"
#include "CreateRoomRequest.hpp"
#include "Response.hpp"
#include "UserRole.hpp"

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

    case PacketType::SEND_MESSAGE_REQUEST:

        break;

    default:
        // Handle unknown packet type
        break;
    }
}
