#pragma once
#include "PacketSerializer.hpp"
#include "BinaryReader.hpp"

class PacketReceiver
{
public:
    template <typename T>
    static bool Receive(int socketFd, uint16_t expectedPacketType, T &response)
    {
        Packet packet;
        if (!PacketSerializer::ReceivePacket(socketFd, packet))
        {
            return false;
        }

        if (packet.header.payloadType != expectedPacketType)
        {
            return false;
        }

        BinaryReader reader(packet.payload);
        response = T::Deserialize(reader);
        return true;
    }
};