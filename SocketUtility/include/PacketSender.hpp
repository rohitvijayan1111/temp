#pragma once
#include "PacketSerializer.hpp"
#include "BinaryWriter.hpp"

class PacketSender
{
public:
    static bool Send(int socketFd, uint16_t packetType)
    {
        Packet packet;
        packet.header.version = 1;
        packet.header.payloadType = packetType;
        packet.header.payloadSize = 0;
        return PacketSerializer::SendPacket(socketFd, packet);
    }

    template <typename T>
    static bool Send(int socketFd, uint16_t packetType, const T &request)
    {
        BinaryWriter writer;
        request.Serialize(writer);

        Packet packet;
        packet.header.version = 1;
        packet.header.payloadType = packetType;
        packet.header.payloadSize = writer.GetBuffer().size();

        packet.payload = writer.GetBuffer();
        return PacketSerializer::SendPacket(socketFd, packet);
    }
};