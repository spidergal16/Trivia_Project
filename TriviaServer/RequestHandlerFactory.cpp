#include "RequestHandlerFactory.h"

LoginRequestHandler* RequestHandlerFactory::createLoginRequestHandler()
{
    return nullptr;
}

LoginManager& RequestHandlerFactory::getLoginManager()
{
    return m_loginManager;
}
