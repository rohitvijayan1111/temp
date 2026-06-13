#pragma once

#include "Packet.hpp"

class PacketSerializer
{
public:

    static bool SendPacket(int socketFd, const Packet& packet);

    static bool ReceivePacket(int socketFd, Packet& packet);
};