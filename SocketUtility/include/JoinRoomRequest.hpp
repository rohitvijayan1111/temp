#pragma once
#include "BinaryReader.hpp"
#include "BinaryWriter.hpp"
#include <cstdint>

struct JoinRoomRequest
{
    uint16_t nRoomId;

    void Serialize(BinaryWriter &writer) const
    {
        writer.WriteUInt16(nRoomId);
    }

    static JoinRoomRequest Deserialize(BinaryReader &reader)
    {
        JoinRoomRequest request;
        request.nRoomId = reader.ReadUInt16();
        return request;
    }
};
