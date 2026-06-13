#pragma once
#include "BinaryReader.hpp"
#include "BinaryWriter.hpp"
#include <cstdint>
#include <string>

struct SendMessageResponse
{
    uint16_t roomId;
    std::string username;
    std::string message;

    void Serialize(BinaryWriter &writer) const
    {
        writer.WriteUInt16(roomId);
        writer.WriteString(username);
        writer.WriteString(message);
    }

    static SendMessageResponse Deserialize(BinaryReader &reader)
    {
        SendMessageResponse response;
        response.roomId = reader.ReadUInt16();
        response.username = reader.ReadString();
        response.message = reader.ReadString();
        return response;
    }
};