#include "RoomManager.h"

void RoomManager::createRoom(LoggedUser user, RoomData data)
{
	Room room(user, data);
	this->m_rooms.insert({ data.id, room });
}

void RoomManager::deleteRoom(int ID)
{
	m_rooms.erase(ID);
}

unsigned int RoomManager::getRoomState(int ID)
{
	for (auto it = this->m_rooms.begin(); it != this->m_rooms.end(); ++it)
	{
		if (it->first == ID)
		{
			return it->second.isActive();
		}
	}
	return 0;
}

std::vector<Room> RoomManager::getRooms()
{
	std::vector<Room> rooms;

	for (auto it = this->m_rooms.begin(); it != this->m_rooms.end(); ++it)
	{
		rooms.push_back(it->second);
	}

	return rooms;
}

Room& RoomManager::getRoom(int ID)
{
	for (auto it = this->m_rooms.begin(); it != this->m_rooms.end(); ++it)
	{
		if (it->first == ID)
		{
			return it->second;
		}
	}

	Room room;
	return room;
}
