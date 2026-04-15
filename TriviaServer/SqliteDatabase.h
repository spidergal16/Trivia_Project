#pragma once

#include "IDatabase.h"

class SqliteDatabase : IDatabase
{
	bool open() override;
	bool close() override;
};