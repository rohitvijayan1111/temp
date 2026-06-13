#pragma once
#include "BinaryWriter.hpp"
#include "BinaryReader.hpp"
#include <string>

struct CreateRoomRequest
{
    std::string strRoomName;
    std::string strUserName;

    void Serialize(BinaryWriter &writer) const
    {
        writer.WriteString(strRoomName);
        writer.WriteString(strUserName);
    }

    static CreateRoomRequest Deserialize(BinaryReader &reader)
    {
        CreateRoomRequest request;
        request.strRoomName = reader.ReadString();
        request.strUserName = reader.ReadString();
        return request;
    }
};