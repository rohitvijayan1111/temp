#pragma once
#include "BinaryReader.hpp"
#include "BinaryWriter.hpp"
#include <string>

struct ApproveSubscriberRequest
{
    std::string strUserName;

    void Serialize(BinaryWriter &writer) const
    {
        writer.WriteString(strUserName);
    }

    static ApproveSubscriberRequest Deserialize(BinaryReader &reader)
    {
        ApproveSubscriberRequest request;
        request.strUserName = reader.ReadString();
        return request;
    }
};
