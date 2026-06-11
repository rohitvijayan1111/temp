#pragma once
#include <unordered_map>
#include <vector>
#include <mutex>

class SessionManager
{
    std::unordered_map<int, int> m_userToSocket;
    std::unordered_map<int, int> m_socketToUser;
    std::mutex m_mutex;

    public:
    CResponse AddSession(int userId, int socketId);
    CResponse RemoveSessionBySocketId(int socketId);
    CDataResponse<int> GetSocketByUserId(int userId) const;
    CDataResponse<int> GetUserIdBySocketId(int socketId) const;
    CDataResponse<std::vector<int>> GetOnlineUsers() const;
};