#pragma once
#include "AuthService.hpp"
#include "EPollManager.hpp"
#include "MessageService.hpp"
#include "RequestDispatcher.hpp"
#include "RoomService.hpp"
#include "SessionManager.hpp"
#include "ThreadPool.hpp"
#include "RoomService.hpp"
#include <cstdint>

class CChatServer
{
private:
    int m_listenSocket;
    uint16_t m_port;
    bool m_IsRunning;
    CEpollManager m_epollManager;
    CThreadPool m_threadPool;
    SessionManager m_sessionManager;
    AuthService m_authService;
    RoomService m_roomService;
    MessageService m_messageService;
    AuthService m_authService;
    RoomService m_roomService;
    RequestDispatcher m_requestDispatcher;

    void AcceptConnection();
    void HandleIncomingPacket(int socketFd);
    void HandleDisconnect(int socketFd);

public:
    CChatServer(uint16_t port = 5000)
        : m_listenSocket(-1), m_port(port), m_IsRunning(false), m_threadPool(4), m_sessionManager(),  m_authService(), m_roomService(), m_messageService(m_sessionManager, m_authService), m_requestDispatcher(m_messageService, m_authService, m_sessionManager, m_roomService)
    {
    }

    void Start();
    void Run();
    void Shutdown();
};
