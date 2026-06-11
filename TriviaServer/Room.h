#pragma once
#include <string>
#include <vector>
#include "LoggedUser.h"
#include "Structs.h"

class Room
{
public:
	Room();
	Room(LoggedUser user, RoomData& data);
	void addUser(LoggedUser user);
	void removeUser(const LoggedUser& user);
	std::vector<string> getAllUsers();
	unsigned int isActive();
	RoomData& getMetadata();

	std::vector<LoggedUser> getLoggedUsersVector() const;

private:
	RoomData m_metadata;
	std::vector<LoggedUser> m_users;
};