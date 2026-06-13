#pragma once
#include <cstdint>

struct PacketHeader
{
    uint16_t version;
    uint16_t payloadType;
    uint32_t payloadSize;
};