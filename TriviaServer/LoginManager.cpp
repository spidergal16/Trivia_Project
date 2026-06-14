#include "LoginManager.h"

#include <iostream>

unsigned int LoginManager::signup(const string& username, const string& password, const string& mail)
{
    bool isUsernameValid = !(m_database->doesUserExist(username));
    if (isUsernameValid == false)
    {        
        return 0;
    }

    int userId = m_database->addNewUser(username, password, mail);

    if (userId == -1)
    {        
        return 0;
    }

    return 1;
}

unsigned int LoginManager::login(const string& username, const string& password)
{
    bool isUsernameValid = (m_database->doesUserExist(username));
    
    if (isUsernameValid == false || !this->m_database->doesPasswordMatch(username, password))
    {
        return 0;
    }

    for (const auto& user : m_loggedUsers)
    {
        if (user.getUsername() == username)
        {
            return 0;
        }
	}

    LoggedUser user = LoggedUser(username);
    this->m_loggedUsers.push_back(user);

    return 1;
}

unsigned int LoginManager::logout(const string& username)
{
    bool isUsernameValid = (m_database->doesUserExist(username));

    if (isUsernameValid == false)
    {
        return 0;
    }

    for (auto it = m_loggedUsers.begin(); it != m_loggedUsers.end(); ++it)
    {
        if (it->getUsername() == username)
        {
            m_loggedUsers.erase(it);
            it = m_loggedUsers.end();
        }
    }

    return 1;
}
