#pragma once
#include "BinaryWriter.hpp"
#include "BinaryReader.hpp"
#include <cstdint>

struct GetMessageHistoryRequest
{
    uint16_t roomId;
    uint16_t startSequence;
    uint8_t pageSize;

    void Serialize(BinaryWriter& writer) const
    {
        writer.WriteUInt16(roomId);
        writer.WriteUInt16(startSequence);
        writer.WriteUInt8(pageSize);
    }

    static GetMessageHistoryRequest Deserialize(
        BinaryReader& reader)
    {
        GetMessageHistoryRequest request;
        request.roomId = reader.ReadUInt16();
        request.startSequence = reader.ReadUInt16();
        request.pageSize = reader.ReadUInt8();

        return request;
    }
};