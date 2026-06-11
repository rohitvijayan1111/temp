#include "ChatServer.hpp"

void CChatServer::Start()
{
    m_listenSocket= socket(AF_INET, SOCK_STREAM, 0); // SOCK_TREAM -> TCP, AP_INET - IPv4, 0 - default protocol

    if (m_listenSocket < 0)
    {
        perror("socket");
        return 1;
    }

    // Configure address
    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET; // IPv4
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(m_port);

    // Bind
    if (bind(m_listenSocket, reinterpret_cast<sockaddr*>(&serverAddr),sizeof(serverAddr)) < 0)
    {
        perror("bind");
        return 1;
    }

    // Listen
    if (listen(m_listenSocket, SOMAXCONN) < 0)
    {
        perror("listen");
        return 1;
    }

    m_epollManager.Initialize();
    m_epollManager.AddSocket(m_listenSocket);
}

void CChatServer::Run()
{
    while(m_running)
    {
        std::vector<SocketEvent> events = m_epollManager.Wait();
        for(std::vector<SocketEvent>& event : events)
        {
            if(event.socketFd == m_listenSocket)
            {
                AcceptConnection();
            }
            else if(event.events & (EPOLLHUP | EPOLLERR))
            {
                HandleDisconnect(event.socketFd);
            }
            else if(event.events & EPOLLIN)
            {
                HandleIncomingPacket(event.socketFd);
            }
        }
    }
}

void CChatServer::AcceptConnection()
{
    
}

void CChatServer::Shutdown()
{
    // close all sockets, clean the memory and stop the port.
}