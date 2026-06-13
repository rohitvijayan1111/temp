#pragma once
#include "BinaryReader.hpp"
#include "BinaryWriter.hpp"
#include "UserRole.hpp"
#include <cstdint>
#include <string>

struct AuthResponse
{
    std::uint16_t nUserId = 0;
    USER_ROLE eUserRole = USER_ROLE::MEMBER;
    std::uint8_t bIsAuthenticated = 0;
    std::string message;

    void Serialize(BinaryWriter &writer) const
    {
        writer.WriteUInt16(nUserId);
        writer.WriteUInt8(static_cast<std::uint8_t>(eUserRole));
        writer.WriteUInt8(bIsAuthenticated);
        writer.WriteString(message);
    }

    static AuthResponse Deserialize(BinaryReader &reader)
    {
        AuthResponse response;
        response.nUserId = reader.ReadUInt16();
        response.eUserRole = static_cast<USER_ROLE>(reader.ReadUInt8());
        response.bIsAuthenticated = reader.ReadUInt8();
        response.message = reader.ReadString();
        return response;
    }
};
