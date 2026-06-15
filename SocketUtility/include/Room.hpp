#pragma once
#include "BinaryReader.hpp"
#include "BinaryWriter.hpp"
#include <cstdint>
#include <string>

struct Room
{
    uint16_t m_nRoomId;
    std::string m_strRoomName;
    std::string m_strOwnerName;

    Room() = default;
    Room(uint16_t nId, const std::string &strName, const std::string &strOwnerName) : m_nRoomId(nId), m_strRoomName(strName), m_strOwnerName(strOwnerName)
    {
    }

    void Serialize(BinaryWriter &writer) const
    {
        writer.WriteUInt16(m_nRoomId);
        writer.WriteString(m_strRoomName);
        writer.WriteString(m_strOwnerName);
    }

    static Room Deserialize(BinaryReader &reader)
    {
        Room room;
        room.m_nRoomId = reader.ReadUInt16();
        room.m_strRoomName = reader.ReadString();
        room.m_strOwnerName = reader.ReadString();
        return room;
    }
};