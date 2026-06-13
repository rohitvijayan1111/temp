#include "RoomService.hpp"
#include "Response.hpp"
#include "Room.hpp"

CResponse RoomService::CreateRoom(const std::string &strRoomName, const std::string &strUserName)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    Room room(m_nextRoomId++, strRoomName, strUserName);
    m_rooms[room.m_nRoomId] = room;

    return CResponse(RESPONSE_STATUS::RS_SUCCESS, "Room created successfully");
}

CResponse RoomService::DeleteRoom(uint16_t roomId)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_rooms.find(roomId);
    if (it == m_rooms.end())
    {
        return CResponse(RESPONSE_STATUS::RS_FAILURE, "Room not found");
    }

    m_rooms.erase(it);
    return CResponse(RESPONSE_STATUS::RS_SUCCESS, "Room deleted successfully");
}

CDataResponse<Room> RoomService::GetRoom(uint16_t roomId)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_rooms.find(roomId);
    if (it == m_rooms.end())
    {
        return CDataResponse<Room>(RESPONSE_STATUS::RS_FAILURE, "Room not found", {});
    }

    return CDataResponse<Room>(RESPONSE_STATUS::RS_SUCCESS, "Room retrieved successfully", it->second);
}
    
CDataResponse<std::vector<Room>> RoomService::GetAllRooms()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    std::vector<Room> rooms;
    for (const std::pair<uint16_t, Room> &pair : m_rooms)
    {
        rooms.push_back(pair.second);
    }
    return CDataResponse<std::vector<Room>>(RESPONSE_STATUS::RS_SUCCESS, "Rooms retrieved successfully", rooms);
}
