#pragma once
#include "BinaryReader.hpp"
#include "BinaryWriter.hpp"
#include <cstdint>
#include <string>

enum class AuthAction : std::uint8_t
{
    SIGNUP = 1,
    SIGNIN = 2
};

struct AuthRequest
{
    std::string username;
    std::string password;
    AuthAction action = AuthAction::SIGNIN;

    void Serialize(BinaryWriter &writer) const
    {
        writer.WriteString(username);
        writer.WriteString(password);
        writer.WriteUInt8(static_cast<std::uint8_t>(action));
    }

    static AuthRequest Deserialize(BinaryReader &reader)
    {
        AuthRequest request;
        request.username = reader.ReadString();
        request.password = reader.ReadString();
        request.action = static_cast<AuthAction>(reader.ReadUInt8());
        return request;
    }
};
