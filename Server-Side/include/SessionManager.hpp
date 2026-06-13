#pragma once
#include "Response.hpp"
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

class SessionManager
{
    std::unordered_map<std::string, int> m_usernameToSocket;
    std::unordered_map<int, std::string> m_socketToUsername;
    std::mutex m_mutex;

public:
    CResponse AddSession(const std::string& username, int socketId);
    CResponse RemoveSessionBySocketId(int socketId);
    CDataResponse<int> GetSocketByUsername(const std::string& username) const;
    CDataResponse<std::string> GetUsernameBySocketId(int socketId) const;
    CDataResponse<std::vector<std::string>> GetOnlineUsers() const;
};