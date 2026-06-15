#pragma once
#include "Room.hpp"
#include "Response.hpp"
#include <unordered_map>
#include <vector>
#include <mutex>

class RoomService
{
private:
    std::unordered_map<uint16_t, Room> m_rooms{{static_cast<uint16_t>(1), Room(1, "Lobby", "admin")}};
    std::mutex m_mutex;
    uint16_t m_nextRoomId = 1;

public:
    CResponse CreateRoom(const std::string &strRoomName, const std::string &strOwnerName);
    CResponse DeleteRoom(uint16_t roomId);
    CDataResponse<Room> GetRoom(uint16_t roomId);
    CDataResponse<std::vector<Room>> GetAllRooms();
};