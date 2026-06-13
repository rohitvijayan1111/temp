#pragma once
#include "BinaryWriter.hpp"
#include "BinaryReader.hpp"
#include <cstdint>

enum class MESSAGE_HISTORY_DIRECTION : uint8_t
{
    MHD_RECENT = 0,
    MHD_NEXT = 1,
    MHD_PREVIOUS = 2,
};

struct GetMessageHistoryRequest
{
    uint16_t roomId;
    uint16_t startSequence;
    uint8_t pageSize;
    MESSAGE_HISTORY_DIRECTION eDirection = MESSAGE_HISTORY_DIRECTION::MHD_RECENT;

    void Serialize(BinaryWriter& writer) const
    {
        writer.WriteUInt16(roomId);
        writer.WriteUInt16(startSequence);
        writer.WriteUInt8(pageSize);
        writer.WriteUInt8(static_cast<uint8_t>(eDirection));
    }

    static GetMessageHistoryRequest Deserialize(
        BinaryReader& reader)
    {
        GetMessageHistoryRequest request;
        request.roomId = reader.ReadUInt16();
        request.startSequence = reader.ReadUInt16();
        request.pageSize = reader.ReadUInt8();
        request.eDirection = static_cast<MESSAGE_HISTORY_DIRECTION>(reader.ReadUInt8());

        return request;
    }
};
