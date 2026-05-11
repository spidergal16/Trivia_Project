#pragma once
#include "Room.h"
#include <vector>
#include <map>

class RoomManager
{
public:
	void createRoom(LoggedUser user, RoomData data);
	void deleteRoom(int ID);
	unsigned int getRoomState(int ID);//1 - currently playing, 0 - waiting to start a game
	std::vector<Room> getRooms();
	Room& getRoom(int ID);

private:
	std::map<int, Room> m_rooms;
};