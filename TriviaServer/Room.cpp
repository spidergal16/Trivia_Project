#include "Room.h"
#include <iostream>

Room::Room() : m_metadata(*(new RoomData()))
{
    this->m_users = std::vector<LoggedUser>();
}

Room::Room(LoggedUser user, RoomData& data) : m_metadata(data)
{
    this->m_users = std::vector<LoggedUser>();
    this->m_users.push_back(user);
    std::cout << "m_users size = " << m_users.size() << std::endl;
}

bool Room::addUser(LoggedUser user)
{
    if(this->m_metadata.maxPlayers <= this->m_users.size())
    {
        return false;
	}

    this->m_users.push_back(user);
    return true;
}

void Room::removeUser(const LoggedUser& user)
{
    auto it = std::find_if(m_users.begin(), m_users.end(), [&user](const LoggedUser& current){
        return current.getUsername() == user.getUsername();
    });

    std::cout << "removing: " << user.getUsername() << std::endl;

    if (it != m_users.end())
    {
        m_users.erase(it);
		std::cout << "removed: " << user.getUsername() << std::endl;
    }
}

std::vector<string> Room::getAllUsers()
{
    std::vector<std::string> users;

    std::cout << "m_users size = " << m_users.size() << std::endl;

    for (const LoggedUser& user : this->m_users)
    {
        users.push_back(user.getUsername());
    }

    return users;
}

unsigned int Room::isActive()
{
    return this->m_metadata.isActive;
}

RoomData& Room::getMetadata()
{
    return this->m_metadata;
}

std::vector<LoggedUser> Room::getLoggedUsersVector() const
{
    return this->m_users;
}
