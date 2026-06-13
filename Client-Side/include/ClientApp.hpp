#pragma once
#include "UserRole.hpp"
#include <array>
#include <atomic>
#include <mutex>
#include <thread>
#include <netinet/in.h>
#include <string>

enum class MemberMenuOption
{
    CREATE_ROOM = 1,
    JOIN_ROOM = 2,
    LIST_ONLINE_USERS = 3,
    REQUEST_SUBSCRIBER_ROLE = 4,
    LOGOUT = 5,
};

const std::array<std::string, 6> g_arrMemberMenuOptions = {
    "Create Room",
    "Join Room",
    "List My Rooms",
    "List Online Users",
    "Request Subscriber Role",
    "Logout"};

enum class SubscriberMenuOption
{
    CREATE_ROOM = 1,
    JOIN_ROOM,
    DELETE_ROOM,
    LIST_MY_ROOMS,
    LIST_ONLINE_USERS,
    LOGOUT,
};

const std::array<std::string, 6> g_arrSubscriberMenuOptions = {
    "Create Room",
    "Join Room",
    "Delete Room",
    "List My Rooms",
    "List Online Users",
    "Logout"};

enum class RootAdminOption
{
    GET_SERVER_STATS = 1,
    LIST_ALL_USERS,
    DISCONNECT_USER,
    REVOKE_USER,
    VIEW_SUBSCRIBER_REQUESTS,
    APPROVE_SUBSCRIBER_REQUEST,
    LOGOUT,
};

const std::array<std::string, 7> g_arrRootAdminMenuOptions = {
    "Get Server Stats",
    "List All Users",
    "Disconnect User",
    "Revoke User",
    "View Subscriber Requests",
    "Approve Subscriber Request",
    "Logout"};

class ClientApp
{
private:
    int m_socketFd = -1;
    USER_ROLE m_userRole;
    std::atomic<bool> m_running{true};
    std::thread m_receiveThread;
    std::mutex m_printMutex;

public:
    ClientApp();
    ~ClientApp();

    bool Connect();
    bool Authenticate();
    void Run();

private:
    void ShowMenu();
    void HandleMemberMenu();
    void HandleSubscriberMenu();
    void HandleRootAdminMenu();
    void Shutdown();
};