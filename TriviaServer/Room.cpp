#include "Room.h"

void Server::addUser(LoggedUser user)
{
    this->m_users.push_back(user);
}

void Server::removeUser(LoggedUser user)
{
    auto it = std::find(this->m_users.begin(), this->m_users.end(), user);
    if (it != this->m_users.end())
    {
        this->m_users.erase(it);
    }
}

std::vector<string> Server::getAllUsers()
{
    std::vector<std::string> users;

    for (const LoggedUser& user : this->m_users)
    {
        users.push_back(user.getUsername());
    }

    return users;
}
