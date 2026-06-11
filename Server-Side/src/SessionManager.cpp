#include "SessionManager.hpp"
#include "Response.hpp"

void SessionManager::AddSession(int userId, int socketId)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_userToSocket[userId] = socketId;
    m_socketToUser[socketId] = userId;
    return CResponse(RESPONSE_STATUS::RS_SUCCESS, "Session added successfully");
}

void SessionManager::RemoveSessionBySocketId(int socketId)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    int userId = m_socketToUser[socketId];
    m_userToSocket.erase(userId);
    m_socketToUser.erase(socketId);
    return CResponse(RESPONSE_STATUS::RS_SUCCESS, "Session removed successfully");
}

int SessionManager::GetSocketByUserId(int userId)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return CDataResponse(
        RESPONSE_STATUS::RS_SUCCESS,
         "Session fetched successfully",
         m_userToSocket[userId];        
         );
}

int SessionManager::GetUserIdBySocketId(int socketId)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return CDataResponse(
        RESPONSE_STATUS::RS_SUCCESS,
         "Session fetched successfully",
         m_userToSocket[userId];        
         );
    return m_socketToUser[socketId];
}

std::vector<int> GetOnlineUsers()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    std::vector<int> vecOnlineUsers;
    for(auto it = m_userToSocket.begin(); it != m_userToSocket.end(); it++)
    {
        vecOnlineUsers.push_back(it->first());
    }
        
    return vecOnlineUsers;
}
