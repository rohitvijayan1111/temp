#pragma once
#include "Response.hpp"
#include <cstdint>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

class SessionManager
{
    std::unordered_map<std::string, int> m_usernameToSocket;
    std::unordered_map<int, std::string> m_socketToUsername;
    std::unordered_map<int, uint16_t> m_socketToActiveRoom;
    std::mutex m_mutex;

public:
    CResponse AddSession(const std::string& username, int socketId);
    CResponse RemoveSessionBySocketId(int socketId);
    CDataResponse<int> GetSocketByUsername(const std::string& username) const;
    CDataResponse<std::string> GetUsernameBySocketId(int socketId) const;
    CDataResponse<std::vector<std::string>> GetOnlineUsers() const;
    CResponse SetActiveRoom(int socketId, uint16_t nRoomId);
    CDataResponse<uint16_t> GetActiveRoomBySocketId(int socketId) const;
};