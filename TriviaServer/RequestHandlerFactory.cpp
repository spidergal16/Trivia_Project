#include "RequestHandlerFactory.h"
#include "RequestHandlerFactory.h"
#include "RequestHandlerFactory.h"

RequestHandlerFactory::RequestHandlerFactory() : m_loginManager(LoginManager(nullptr))
{    
}

RequestHandlerFactory::RequestHandlerFactory(IDatabase* database) : m_loginManager(LoginManager(database))
{
    m_database = database;    
}

LoginRequestHandler* RequestHandlerFactory::createLoginRequestHandler()
{
    LoginRequestHandler* loginHandler = new LoginRequestHandler(this->m_loginManager, *this);

    return loginHandler;
}

LoginManager& RequestHandlerFactory::getLoginManager()
{
    return m_loginManager;
}
