#pragma once
#include <cstdint>
#include <vector>

struct SocketEvent
{
    int socketFd;
    uint32_t events;
};

class CEpollManager
{
private:
    int m_epollFd;

public:
    CEpollManager() : m_epollFd(-1) {}

    bool Initialize();
    bool AddSocket(int socketFd);
    bool RemoveSocket(int socketFd);
    std::vector<SocketEvent> Wait();
    void Shutdown();
};