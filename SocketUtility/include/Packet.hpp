#pragma once
#include "PacketHeader.hpp"
#include <cstdint>
#include <vector>

struct Packet
{
    PacketHeader header;
    std::vector<uint8_t> payload;
};