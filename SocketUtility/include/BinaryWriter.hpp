#pragma once
#include <vector>
#include <string>
#include <cstdint>

class BinaryWriter
{
    std::vector<uint8_t> m_buffer;

public:
    const std::vector<uint8_t> &GetBuffer() const
    {
        return m_buffer;
    }

    void WriteUInt8(uint8_t value)
    {
        m_buffer.push_back(value);
    }

    void WriteUInt16(uint16_t value)
    {
        const uint8_t *ptrData = reinterpret_cast<uint8_t *>(&value);
        m_buffer.insert(m_buffer.end(), ptrData, ptrData + sizeof(value));
    }

    void WriteUInt32(uint32_t value)
    {
        const uint8_t *ptr = reinterpret_cast<const uint8_t *>(&value);
        m_buffer.insert(m_buffer.end(), ptr, ptr + sizeof(value));
    }

    void WriteUInt64(uint64_t value)
    {
        const uint8_t *ptr = reinterpret_cast<const uint8_t *>(&value);
        m_buffer.insert(m_buffer.end(), ptr, ptr + sizeof(value));
    }

    void WriteString(const std::string &value)
    {
        WriteUInt32(static_cast<uint32_t>(value.size()));
        const uint8_t *ptr = reinterpret_cast<const uint8_t *>(value.data());
        m_buffer.insert(m_buffer.end(), ptr, ptr + value.size());
    }

    void Write(const std::vector<std::string> &vecData)
    {
        WriteUInt32(static_cast<uint32_t>(vecData.size()));
        for (const std::string &item : vecData)
        {
            WriteString(item);
        }
    }

    template <typename T>
    void Write(const std::vector<T> &vecData)
    {
        WriteUInt32(static_cast<uint32_t>(vecData.size()));
        for (const auto &item : vecData)
        {
            item.Serialize(*this);
        }
    }
};