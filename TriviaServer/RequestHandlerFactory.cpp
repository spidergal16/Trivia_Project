#include "RequestHandlerFactory.h"
#include "RequestHandlerFactory.h"
#include "RequestHandlerFactory.h"

RequestHandlerFactory::RequestHandlerFactory()
{

}

RequestHandlerFactory::RequestHandlerFactory(IDatabase* database)
{
    m_database = database;
    m_loginManager = LoginManager();
}

LoginRequestHandler* RequestHandlerFactory::createLoginRequestHandler()
{
    LoginRequestHandler* loginHandler = new LoginRequestHandler(this);

    return loginHandler;
}

LoginManager& RequestHandlerFactory::getLoginManager()
{
    return m_loginManager;
}
