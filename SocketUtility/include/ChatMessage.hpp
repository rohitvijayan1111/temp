#pragma once
#include <cstdint>
#include <string>

struct ChatMessage
{
    uint32_t sequenceNumber;
    std::string username;
    std::string message;
};