#pragma once
#include "ErrorCode.hpp"
#include "BinaryReader.hpp"
#include "BinaryWriter.hpp"
#include <string>
/**
 * @brief Represents the status of an operation or response.
 *
 * Used to indicate whether an operation was successful, failed,
 * or returned informational/warning output.
 */
enum class RESPONSE_STATUS
{
    RS_SUCCESS,
    RS_WARNING,
    RS_FAILURE,
    RS_INFO,
    RS_HEADER,
};

/**
 * @brief Base response class used to return status and message.
 *
 * Encapsulates the result of an operation along with a human-readable message.
 */
class CResponse
{
public:
    RESPONSE_STATUS m_eResponseType;
    std::string m_strMessage;
    ERROR_CODE m_eErrorCode;

    CResponse() = default;
    /**
     * @brief Constructs a response object.
     *
     * @param eType Type of response status.
     * @param strMessage Message describing the response.
     */
    CResponse(RESPONSE_STATUS eType, const std::string &strMessage, const ERROR_CODE &eErrorCode = ERROR_CODE::NONE) : m_eResponseType(eType), m_strMessage(strMessage), m_eErrorCode(eErrorCode) {}

    /**
     * @brief Combines error code and message into a single formatted string.
     */
    std::string GetFullMessage() const
    {
        if (m_eErrorCode == ERROR_CODE::NONE)
        {
            return m_strMessage;
        }

        return m_strMessage + " (Error Code: " + std::to_string(static_cast<int>(m_eErrorCode)) + ")";
    }

    void Serialize(BinaryWriter &writer) const
    {
        writer.WriteUInt8(static_cast<uint8_t>(m_eResponseType));
        writer.WriteString(m_strMessage);
    }

    static CResponse Deserialize(BinaryReader &reader)
    {
        CResponse response;
        response.m_eResponseType = static_cast<RESPONSE_STATUS>(reader.ReadUInt8());
        response.m_strMessage = reader.ReadString();
        return response;
    }
};

/**
 * @brief Generic response class that includes data along with status and message.
 *
 * Extends CResponse to include a payload of type T.
 *
 * @tparam T Type of data being returned in the response.
 */
template <typename T>
class CDataResponse : public CResponse
{
public:
    T m_data;
    
    CDataResponse() = default;
    /**
     * @brief Constructs a data response object.
     *
     * @param eType Response status.
     * @param strMessage Response message.
     * @param data Data payload.
     */
    CDataResponse(RESPONSE_STATUS eType, const std::string &strMessage, const T &data, const ERROR_CODE &eErrorCode = ERROR_CODE::NONE)
        : CResponse(eType, strMessage, eErrorCode), m_data(data)
    {
    }

    /**
     * @brief Combines error code and message into a single formatted string.
     */
    std::string GetFullMessage() const
    {
        if (m_eErrorCode == ERROR_CODE::NONE)
        {
            return m_strMessage;
        }

        return m_strMessage + " (Error Code: " + std::to_string(static_cast<int>(m_eErrorCode)) + ")";
    }

    void Serialize(BinaryWriter &writer) const
    {
        CResponse::Serialize(writer);
        writer.Write(m_data);
    }

    static CDataResponse Deserialize(BinaryReader &reader)
    {
        CDataResponse<T> response;
        response.m_eResponseType = static_cast<RESPONSE_STATUS>(reader.ReadUInt8());
        response.m_strMessage = reader.ReadString();
        reader.Read(response.m_data);
        return response;
    }
};