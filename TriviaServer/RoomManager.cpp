#include "RoomManager.h"
#include <iostream>

void RoomManager::createRoom(LoggedUser user, RoomData data)
{
	std::cout << "room id: " << data.id << std::endl;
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

std::vector<RoomData> RoomManager::getRoomsData()
{
	std::vector<RoomData> roomsData;

	for (auto it = this->m_rooms.begin(); it != this->m_rooms.end(); ++it)
	{
		roomsData.push_back(it->second.getMetadata());
	}

	return roomsData;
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

	throw std::runtime_error("Room not found");
}
