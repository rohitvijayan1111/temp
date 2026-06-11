#include "EpollManager.hpp"
#include <sys/epoll.h>
#include <unistd.h>
#include <iostream>

bool CEpollManager::Initialize()
{
    m_epollFd = epoll_create1(0);

    if(m_epollFd < 0)
    {
        perror("epoll_create1");
        return false;
    }

    return true;
}

bool CEpollManager::AddSocket(int socketFd)
{
    epoll_event event{};

    event.events = EPOLLIN;
    event.data.fd = socketFd;

    int result = epoll_ctl(m_epollFd,EPOLL_CTL_ADD,socketFd,&event);

    if(result < 0)
    {
        perror("epoll_ctl ADD");
        return false;
    }

    return true;
}

bool CEpollManager::RemoveSocket(int socketFd)
{
    int result = epoll_ctl(m_epollFd,EPOLL_CTL_DEL,socketFd,nullptr);

    if(result < 0)
    {
        perror("epoll_ctl DEL");
        return false;
    }

    return true;
}

std::vector<SocketEvent> CEpollManager::Wait()
{
    constexpr int MAX_EVENTS = 64;
    epoll_event events[MAX_EVENTS];
    int eventCount =epoll_wait(m_epollFd,events,MAX_EVENTS,-1);
    std::vector<SocketEvent> readyEvents;

    if(eventCount < 0)
    {
        perror("epoll_wait");
        return readyEvents;
    }

    for(int i = 0; i < eventCount; ++i)
    {
        SocketEvent event;
        event.socketFd = events[i].data.fd;
        event.events =events[i].events;
        readyEvents.push_back(event);
    }

    return readyEvents;
}

void CEpollManager::Shutdown()
{
    if(m_epollFd >= 0)
    {
        close(m_epollFd);
        m_epollFd = -1;
    }
}