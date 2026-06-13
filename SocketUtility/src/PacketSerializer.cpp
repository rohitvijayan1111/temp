#include "PacketSerializer.hpp"
#include "SocketUtils.hpp"
#include "ConsoleIO.hpp"
#include <iostream>

namespace
{
    constexpr uint16_t PROTOCOL_VERSION = 1;
    constexpr uint32_t MAX_PACKET_SIZE = 4 * 1024;
}

bool PacketSerializer::SendPacket(int socketFd, const Packet &packet)
{
    if (!SocketUtils::SendAll(socketFd, reinterpret_cast<const uint8_t *>(&packet.header), sizeof(PacketHeader)))
    {
        return false;
    }

    if (packet.header.payloadSize > 0)
    {
        if (!SocketUtils::SendAll(
                socketFd,
                packet.payload.data(),
                packet.payload.size()))
        {
            return false;
        }
    }

    return true;
}

bool PacketSerializer::ReceivePacket(int socketFd, Packet &packet)
{
    PacketHeader header;
    if (!SocketUtils::RecvAll(socketFd, reinterpret_cast<uint8_t *>(&header), sizeof(PacketHeader)))
    {
        return false;
    }

    if (header.version != PROTOCOL_VERSION)
    {
        ConsoleIO::PrintMessage("Invalid protocol version", RESPONSE_STATUS::RS_FAILURE);
        return false;
    }

    if (header.payloadSize > MAX_PACKET_SIZE)
    {
        ConsoleIO::PrintMessage("Packet too large", RESPONSE_STATUS::RS_FAILURE);
        return false;
    }

    packet.header = header;
    packet.payload.resize(header.payloadSize);
    if (header.payloadSize > 0)
    {
        if (!SocketUtils::RecvAll(socketFd, packet.payload.data(), header.payloadSize))
        {
            return false;
        }
    }

    return true;
}