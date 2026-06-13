#pragma once
#define LOBBY_ROOM_ID 1
#include "UserRole.hpp"
#include <string>
#include <vector>
#include <cstdint>

struct UserInfo
{
    std::string m_strUsername;
    std::string m_strPassword;
    USER_ROLE m_eRole;
    std::vector<uint16_t> m_vecRoomIds{LOBBY_ROOM_ID};

    UserInfo() = default;
    UserInfo(const std::string &strName, const std::string &strPassword, USER_ROLE eRole)
        : m_strUsername(strName), m_strPassword(strPassword), m_eRole(eRole)
    {
    }
};