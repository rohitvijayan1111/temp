#include "SessionManager.hpp"

CResponse SessionManager::AddSession(const std::string& username, int socketId)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (!username.empty())
    {
        auto existing = m_usernameToSocket.find(username);
        if (existing != m_usernameToSocket.end())
        {
            m_socketToUsername.erase(existing->second);
        }

        m_usernameToSocket[username] = socketId;
    }

    m_socketToUsername[socketId] = username;

    return CResponse(RESPONSE_STATUS::RS_SUCCESS, "Session added successfully");
}

CResponse SessionManager::RemoveSessionBySocketId(int socketId)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    auto socketIt = m_socketToUsername.find(socketId);

    if (socketIt == m_socketToUsername.end())
    {
        return CResponse(RESPONSE_STATUS::RS_FAILURE, "Socket session not found");
    }

    const std::string username = socketIt->second;
    m_usernameToSocket.erase(username);
    m_socketToUsername.erase(socketIt);

    return CResponse(RESPONSE_STATUS::RS_SUCCESS, "Session removed successfully");
}

CDataResponse<int> SessionManager::GetSocketByUsername(const std::string& username) const
{
    const_cast<SessionManager*>(this)->m_mutex.lock();
    auto it = m_usernameToSocket.find(username);

    if (it == m_usernameToSocket.end())
    {
        return CDataResponse<int>(RESPONSE_STATUS::RS_FAILURE, "User is not online", -1);
    }

    const_cast<SessionManager*>(this)->m_mutex.unlock();
    return CDataResponse<int>(RESPONSE_STATUS::RS_SUCCESS, "Session fetched successfully", it->second);
}

CDataResponse<std::string> SessionManager::GetUsernameBySocketId(int socketId) const
{
    const_cast<SessionManager*>(this)->m_mutex.lock();
    auto it = m_socketToUsername.find(socketId);

    if (it == m_socketToUsername.end())
    {
        return CDataResponse<std::string>(RESPONSE_STATUS::RS_FAILURE, "Socket session not found", "");
    }

    const_cast<SessionManager*>(this)->m_mutex.unlock();
    return CDataResponse<std::string>(RESPONSE_STATUS::RS_SUCCESS, "Session fetched successfully", it->second);
}

CDataResponse<std::vector<std::string>> SessionManager::GetOnlineUsers() const
{
    const_cast<SessionManager*>(this)->m_mutex.lock();
    std::vector<std::string> onlineUsers;

    for (const auto& pair : m_usernameToSocket)
    {
        if (!pair.first.empty())
        {
            onlineUsers.push_back(pair.first);
        }
    }

    const_cast<SessionManager*>(this)->m_mutex.unlock();
    return CDataResponse<std::vector<std::string>>(RESPONSE_STATUS::RS_SUCCESS, "Online users fetched successfully", onlineUsers);
}