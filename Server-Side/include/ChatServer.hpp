#pragma once
#include "EPollManager.hpp"

class CChatServer
{
    private:
    int m_listenSocket;
    uint16_t m_port;
    bool m_IsRunning;
    EpollManager m_epollManager;
    ThreadPool m_threadPool;
    SessionManager m_sessionManager;
    RequestDispatcher m_dispatcher;

    void AcceptConnection();
    void HandleIncomingPacket();
    void HandleDisconnect();

    public:
    void Start();
    void Run();
    void Shutdown();
};
