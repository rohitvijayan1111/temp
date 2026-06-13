#pragma once
#include "BinaryReader.hpp"
#include "BinaryWriter.hpp"

struct StringResponse
{
    std::string message;

    void Serialize(BinaryWriter &writer) const
    {
        writer.WriteString(message);
    }

    static StringResponse Deserialize(BinaryReader &reader)
    {
        StringResponse response;
        response.message = reader.ReadString();
        return response;
    }
};