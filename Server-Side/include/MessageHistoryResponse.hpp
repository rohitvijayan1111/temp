#pragma once
#include "BinaryReader.hpp"
#include "BinaryWriter.hpp"
#include "ChatMessage.hpp"
#include <vector>

struct MessageHistoryResponse
{
    std::vector<ChatMessage> messages;

    void Serialize(BinaryWriter& writer) const
    {
        writer.WriteUInt32(messages.size());
        for (const auto& msg : messages)
        {
            writer.WriteUInt32(msg.sequenceNumber);
            writer.WriteString(msg.username);
            writer.WriteString(msg.message);
        }
    }

    static MessageHistoryResponse Deserialize(BinaryReader& reader)
    {
        MessageHistoryResponse response;
        const uint32_t count = reader.ReadUInt32();
        response.messages.resize(count);
        for (uint32_t i = 0; i < count; ++i)
        {
            response.messages[i].sequenceNumber = reader.ReadUInt32();
            response.messages[i].username = reader.ReadString();
            response.messages[i].message = reader.ReadString();
        }
        return response;
    }
};