#include "ChatServer.hpp"
#include <iostream>

int main()
{
    CChatServer server(5000);
    server.Start();
    server.Run();
    server.Shutdown();
    return 0;
}