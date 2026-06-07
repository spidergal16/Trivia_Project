#include "Room.h"

Room::Room()
{
}

Room::Room(LoggedUser user, RoomData data)
{
    this->m_metadata = data;
    this->m_users.push_back(user);
}

void Room::addUser(LoggedUser user)
{
    this->m_users.push_back(user);
}

void Room::removeUser(LoggedUser user)
{
    auto it = std::find(this->m_users.begin(), this->m_users.end(), user);
    if (it != this->m_users.end())
    {
        this->m_users.erase(it);
    }
}

std::vector<string> Room::getAllUsers()
{
    std::vector<std::string> users;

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

RoomData Room::getMetadata()
{
    return this->m_metadata;
}

std::vector<LoggedUser> Room::getLoggedUsersVector() const
{
    return this->m_users;
}
