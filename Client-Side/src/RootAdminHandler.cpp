#include "RootAdminHandler.hpp"
#include "ApproveSubscriberRequest.hpp"

void RootAdminHandler::HandleViewSubscriberRequests()
{
    if (!PacketSender::Send(m_socketFd, PacketType::GET_SUBSCRIBER_REQUESTS))
    {
        ConsoleIO::PrintMessage("Failed to request subscriber requests.", RESPONSE_STATUS::RS_FAILURE);
        return;
    }

    CDataResponse<std::vector<std::string>> response;
    if (!PacketReceiver::Receive<CDataResponse<std::vector<std::string>>>(m_socketFd, PacketType::RESPONSE, response))
    {
        ConsoleIO::PrintMessage("Failed to receive subscriber requests.", RESPONSE_STATUS::RS_FAILURE);
        return;
    }

    if (response.m_data.empty())
    {
        ConsoleIO::PrintMessage(response.GetFullMessage(), response.m_eResponseType);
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

void RootAdminHandler::HandleApproveSubscriberRequest()
{
    std::string strUserName = ConsoleIO::GetString("Enter username to approve as subscriber: ");

    ApproveSubscriberRequest request;
    request.strUserName = strUserName;
    if (!PacketSender::Send(m_socketFd, PacketType::APPROVE_SUBSCRIBER_REQUEST, request))
    {
        ConsoleIO::PrintMessage("Failed to send approval request.", RESPONSE_STATUS::RS_FAILURE);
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
