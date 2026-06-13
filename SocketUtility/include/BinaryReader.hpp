#pragma once

#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <stdexcept>

class BinaryReader
{
private:
    const std::vector<uint8_t> &m_buffer;
    size_t m_offset = 0;

public:
    explicit BinaryReader(const std::vector<uint8_t> &buffer) : m_buffer(buffer)
    {
    }

private:
    void ValidateRead(size_t bytesToRead)
    {
        if (m_offset + bytesToRead > m_buffer.size())
        {
            throw std::runtime_error("Attempted to read past buffer.");
        }
    }

public:
    uint8_t ReadUInt8()
    {
        ValidateRead(sizeof(uint8_t));
        return m_buffer[m_offset++];
    }

    uint16_t ReadUInt16()
    {
        ValidateRead(sizeof(uint16_t));
        uint16_t value;
        std::memcpy(&value, m_buffer.data() + m_offset, sizeof(value));
        m_offset += sizeof(value);
        return value;
    }

    uint32_t ReadUInt32()
    {
        ValidateRead(sizeof(uint32_t));
        uint32_t value;
        std::memcpy(&value, m_buffer.data() + m_offset, sizeof(value));
        m_offset += sizeof(value);
        return value;
    }

    uint64_t ReadUInt64()
    {
        ValidateRead(sizeof(uint64_t));
        uint64_t value;
        std::memcpy(&value, m_buffer.data() + m_offset, sizeof(value));
        m_offset += sizeof(value);
        return value;
    }

    std::string ReadString()
    {
        uint32_t length = ReadUInt32();
        ValidateRead(length);
        std::string result(reinterpret_cast<const char *>(m_buffer.data() + m_offset), length);
        m_offset += length;
        return result;
    }

    template <typename T>
    void Read(T &data)
    {
        data = T::Deserialize(*this);
    }

    void Read(std::vector<std::string> &vecData)
    {
        uint32_t count = ReadUInt32();
        vecData.clear();
        for (uint32_t i = 0; i < count; i++)
        {
            vecData.push_back(ReadString());
        }
    }

    template <typename T>
    void Read(std::vector<T> &vecData)
    {
        uint32_t count = ReadUInt32();
        vecData.clear();
        for (uint32_t i = 0; i < count; i++)
        {
            vecData.push_back(T::Deserialize(*this));
        }
    }
};