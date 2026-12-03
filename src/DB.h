#pragma once
#include <QSqlDatabase>
#include "System.h"

class QSqlQuery;

class DB {
    QSqlDatabase db;

    bool error(QSqlQuery& query);

public:
    bool open();
    bool createTables();
    bool save(const System& system);
    bool load(System& system);
};
