#pragma once
#include "Room.h"
#include <vector>
#include <map>
#include <stdexcept>

class RoomManager
{
public:
	void createRoom(LoggedUser user, RoomData& data);
	void deleteRoom(unsigned int ID);
	unsigned int getRoomState(unsigned int ID);//1 - currently playing, 0 - waiting to start a game
	std::vector<Room> getRooms();
	std::vector<RoomData> getRoomsData();
	Room& getRoom(int ID);

private:
	std::map<int, Room*> m_rooms;
};