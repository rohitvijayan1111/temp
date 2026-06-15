#include "AuthService.hpp"
#include <algorithm>

AuthService::AuthService()
{
    m_users["admin"] = UserInfo("admin", "admin123", USER_ROLE::ROOT_ADMIN);
    m_users["alex"] = UserInfo("alex", "alex123", USER_ROLE::SUBSCRIBER);
    m_users["rohit"] = UserInfo("rohit", "rohit123", USER_ROLE::MEMBER);
}

CResponse AuthService::Signup(const std::string &username, const std::string &password)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_users.find(username);
    if (it != m_users.end())
    {
        return CResponse(RESPONSE_STATUS::RS_FAILURE, "User already exists");
    }

    uint32_t newUserId = m_users.size() + 1;
    UserInfo user(username, password, USER_ROLE::MEMBER);

    m_users[username] = user;
    return CResponse(RESPONSE_STATUS::RS_SUCCESS, "Signup successful");
}

CDataResponse<UserInfo> AuthService::Signin(const std::string &username, const std::string &password)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_users.find(username);
    if (it == m_users.end())
    {
        return CDataResponse<UserInfo>(RESPONSE_STATUS::RS_FAILURE, "User not found", {});
    }
    else if (it->second.m_strPassword != password)
    {
        return CDataResponse<UserInfo>(RESPONSE_STATUS::RS_FAILURE, "Invalid password", {});
    }

    return CDataResponse<UserInfo>(RESPONSE_STATUS::RS_SUCCESS, "Login successful", it->second);
}

CDataResponse<std::unordered_set<uint16_t>> AuthService::GetRoomMemberships(uint16_t userId)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_roomMemberships.empty())
    {
        return CDataResponse<std::unordered_set<uint16_t>>(RESPONSE_STATUS::RS_FAILURE, "No room memberships found", {});
    }

    return CDataResponse<std::unordered_set<uint16_t>>(RESPONSE_STATUS::RS_SUCCESS, "Room memberships retrieved successfully", m_roomMemberships);
}

CResponse AuthService::RequestSubscriberRole(const std::string &strUserName)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_users.find(strUserName);
    if (it == m_users.end())
    {
        return CResponse(RESPONSE_STATUS::RS_FAILURE, "User not found");
    }

    if (it->second.m_eRole != USER_ROLE::MEMBER)
    {
        return CResponse(RESPONSE_STATUS::RS_FAILURE, "Only members can request the subscriber role");
    }

    if (std::find(m_vecSubscriberRequests.begin(), m_vecSubscriberRequests.end(), strUserName) != m_vecSubscriberRequests.end())
    {
        return CResponse(RESPONSE_STATUS::RS_WARNING, "Subscriber role request already submitted");
    }

    m_vecSubscriberRequests.push_back(strUserName);
    return CResponse(RESPONSE_STATUS::RS_SUCCESS, "Subscriber role request submitted successfully");
}

CResponse AuthService::UpgradeUserToSubscriber(std::string userName)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    auto userIt = m_users.find(userName);
    if (userIt == m_users.end())
    {
        return CResponse(RESPONSE_STATUS::RS_FAILURE, "User not found");
    }

    UserInfo &user = userIt->second;
    if (user.m_eRole == USER_ROLE::SUBSCRIBER || user.m_eRole == USER_ROLE::ROOT_ADMIN)
    {
        return CResponse(RESPONSE_STATUS::RS_FAILURE, "User is already a subscriber or admin");
    }

    user.m_eRole = USER_ROLE::SUBSCRIBER;
    auto removeIt = std::remove(m_vecSubscriberRequests.begin(), m_vecSubscriberRequests.end(), userName);
    m_vecSubscriberRequests.erase(removeIt, m_vecSubscriberRequests.end());
    return CResponse(RESPONSE_STATUS::RS_SUCCESS, "User upgraded to subscriber successfully");
}

CDataResponse<std::vector<std::string>> AuthService::GetSubscriberRequests()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_vecSubscriberRequests.empty())
    {
        return CDataResponse<std::vector<std::string>>(RESPONSE_STATUS::RS_FAILURE, "No subscriber requests found", {});
    }

    return CDataResponse<std::vector<std::string>>(RESPONSE_STATUS::RS_SUCCESS, "Subscriber requests retrieved successfully", m_vecSubscriberRequests);
}

CResponse AuthService::JoinRoom(const std::string &strUserName, uint16_t nRoomId)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_users.find(strUserName);
    if (it == m_users.end())
    {
        return CResponse(RESPONSE_STATUS::RS_FAILURE, "User not found");
    }

    std::vector<uint16_t> &vecRoomIds = it->second.m_vecRoomIds;
    if (std::find(vecRoomIds.begin(), vecRoomIds.end(), nRoomId) == vecRoomIds.end())
    {
        vecRoomIds.push_back(nRoomId);
    }

    return CResponse(RESPONSE_STATUS::RS_SUCCESS, "Joined room successfully");
}

CDataResponse<std::vector<std::string>> AuthService::GetRoomMembers(uint16_t nRoomId)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    std::vector<std::string> vecMembers;
    for (const auto &pair : m_users)
    {
        const std::vector<uint16_t> &vecRoomIds = pair.second.m_vecRoomIds;
        if (std::find(vecRoomIds.begin(), vecRoomIds.end(), nRoomId) != vecRoomIds.end())
        {
            vecMembers.push_back(pair.first);
        }
    }

    return CDataResponse<std::vector<std::string>>(RESPONSE_STATUS::RS_SUCCESS, "Room members retrieved successfully", vecMembers);
}
