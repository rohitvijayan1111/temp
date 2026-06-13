#pragma once
#include <cstddef>
#include <cstdint>

class SocketUtils
{
public:

    static bool SendAll(int socketFd, const uint8_t* data, size_t length);

    static bool RecvAll(int socketFd, uint8_t* buffer, size_t length);
};