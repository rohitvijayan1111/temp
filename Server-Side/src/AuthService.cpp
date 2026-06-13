#include "AuthService.hpp"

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

CResponse AuthService::UpgradeUserToSubscriber(std::string userName)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_users.find(userName);
    if (it == m_users.end())
    {
        return CResponse(RESPONSE_STATUS::RS_FAILURE, "User not found");
    }

    UserInfo &user = it->second;
    if (user.m_eRole == USER_ROLE::SUBSCRIBER || user.m_eRole == USER_ROLE::ROOT_ADMIN)
    {
        return CResponse(RESPONSE_STATUS::RS_FAILURE, "User is already a subscriber or admin");
    }

    user.m_eRole = USER_ROLE::SUBSCRIBER;
    return CResponse(RESPONSE_STATUS::RS_SUCCESS, "User upgraded to subscriber successfully");
}

CDataResponse<std::vector<UserInfo>> AuthService::GetSubscriberRequests()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    std::vector<UserInfo> requests;
    for (const auto &strUserName : m_vecSubscriberRequests)
    {
        requests.push_back(m_users[strUserName]);
    }

    if (requests.empty())
    {
        return CDataResponse<std::vector<UserInfo>>(RESPONSE_STATUS::RS_FAILURE, "No subscriber requests found", {});
    }

    return CDataResponse<std::vector<UserInfo>>(RESPONSE_STATUS::RS_SUCCESS, "Subscriber requests retrieved successfully", requests);
}