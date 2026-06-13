#pragma once
#include "Room.hpp"
#include "Response.hpp"
#include <unordered_map>
#include <vector>
#include <mutex>

class RoomService
{
private:
    std::unordered_map<uint16_t, Room> m_rooms;
    std::mutex m_mutex;
    uint16_t m_nextRoomId = 1;

public:
    CResponse CreateRoom(const std::string &strRoomName, const std::string &strOwnerName);
    CResponse DeleteRoom(uint16_t roomId);
    CDataResponse<Room> GetRoom(uint16_t roomId);
    CDataResponse<std::vector<Room>> GetAllRooms();
};