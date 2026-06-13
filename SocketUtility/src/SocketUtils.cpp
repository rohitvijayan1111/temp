#include "SocketUtils.hpp"
#include <sys/socket.h>
#include <unistd.h>

bool SocketUtils::SendAll(int socketFd,const uint8_t* data, size_t length)
{
    size_t totalSent = 0;

    while(totalSent < length)
    {
        ssize_t bytesSent = send(socketFd, data + totalSent, length - totalSent, 0);

        if(bytesSent <= 0)
        {
            return false;
        }

        totalSent += bytesSent;
    }

    return true;
}

bool SocketUtils::RecvAll(int socketFd,uint8_t* buffer,size_t length)
{
    size_t totalReceived = 0;
    while(totalReceived < length)
    {
        ssize_t bytesReceived = recv(socketFd, buffer + totalReceived, length - totalReceived, 0);

        if(bytesReceived <= 0)
        {
            return false;
        }

        totalReceived += bytesReceived;
    }

    return true;
}