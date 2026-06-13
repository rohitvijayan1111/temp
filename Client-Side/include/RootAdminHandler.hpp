#pragma once
#include "ConsoleIO.hpp"
#include "PacketSender.hpp"
#include "PacketReceiver.hpp"
#include "PacketType.hpp"
#include "Response.hpp"
#include <string>
#include <vector>

class RootAdminHandler
{
    int m_socketFd;

public:
    RootAdminHandler(int socketFd) : m_socketFd(socketFd)
    {
    }

    void HandleViewSubscriberRequests();
    void HandleApproveSubscriberRequest();
};
