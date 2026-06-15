#pragma once
#include "UserInfo.hpp"
#include "Response.hpp"
#include "Room.hpp"
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <mutex>
#include <string>

class AuthService
{
private:
    std::unordered_map<std::string, UserInfo> m_users;
    std::mutex m_mutex;
    std::unordered_set<uint16_t> m_roomMemberships;
    std::vector<std::string> m_vecSubscriberRequests;

public:
    AuthService();
    CResponse Signup(const std::string &username, const std::string &password);
    CDataResponse<UserInfo> Signin(const std::string &username, const std::string &password);
    CDataResponse<std::unordered_set<uint16_t>> GetRoomMemberships(uint16_t userId);
    CDataResponse<std::vector<std::string>> GetSubscriberRequests();
    CResponse RequestSubscriberRole(const std::string &strUserName);
    CResponse UpgradeUserToSubscriber(std::string strUserName);
    CResponse JoinRoom(const std::string &strUserName, uint16_t nRoomId);
    CDataResponse<std::vector<std::string>> GetRoomMembers(uint16_t nRoomId);
};