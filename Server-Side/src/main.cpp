#include <iostream>
#include <cstring>

#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main()
{
    const int PORT = 5000;

    // Create socket
    

    std::cout << "Server listening on port " << PORT << std::endl;

    sockaddr_in clientAddr{};
    socklen_t clientLen = sizeof(clientAddr);

    // Accept client
    int clientFd = accept(listenFd,reinterpret_cast<sockaddr*>(&clientAddr),&clientLen);

    if (clientFd < 0)
    {
        perror("accept");
        return 1;
    }

    std::cout << "Client connected" << std::endl;

    char buffer[1024] = {};

    // Receive
    ssize_t bytesReceived = recv(clientFd, buffer,sizeof(buffer) - 1, 0);

    if (bytesReceived > 0)
    {
        buffer[bytesReceived] = '\0';

        std::cout
            << "Received from client: "
            << buffer
            << std::endl;
    }

    // Reply
    const char* response =
        "Hello Client";

    send(clientFd, response, strlen(response), 0);

    close(clientFd);
    close(listenFd);

    return 0;
}