#pragma once
#include "BinaryReader.hpp"
#include "BinaryWriter.hpp"
#include <cstdint>
#include <string>

struct SendMessageRequest
{
    std::string message;

    void Serialize(BinaryWriter& writer) const
    {
        writer.WriteString(message);
    }

    static SendMessageRequest Deserialize(BinaryReader& reader)
    {
        SendMessageRequest request;
        request.message = reader.ReadString();
        return request;
    }
};