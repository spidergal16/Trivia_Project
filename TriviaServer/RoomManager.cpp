#include "RoomManager.h"
#include <iostream>

void RoomManager::createRoom(LoggedUser user, RoomData& data)
{
	m_rooms[data.id] = new Room(user, data);
}

void RoomManager::deleteRoom(unsigned int ID)
{
	auto it = m_rooms.find(ID);
	if (it != m_rooms.end())
	{
		it->second->getMetadata().isActive = 0;
		delete it->second;
		m_rooms.erase(it);
	}
}

unsigned int RoomManager::getRoomState(unsigned int ID)
{
	for (auto it = this->m_rooms.begin(); it != this->m_rooms.end(); ++it)
	{
		if (it->first == ID)
		{
			return it->second->isActive();
		}
	}
	return 0;
}

std::vector<Room> RoomManager::getRooms()
{
	std::vector<Room> rooms;

	for (auto it = this->m_rooms.begin(); it != this->m_rooms.end(); ++it)
	{
		rooms.push_back(*(it->second));
	}

	return rooms;
}

std::vector<RoomData> RoomManager::getRoomsData()
{
	std::vector<RoomData> roomsData;

	for (auto it = this->m_rooms.begin(); it != this->m_rooms.end(); ++it)
	{
		roomsData.push_back(it->second->getMetadata());
	}

	return roomsData;
}

Room& RoomManager::getRoom(int id)
{
	return *(m_rooms.at(id));
}
