#pragma once
#include <QSqlDatabase>
#include <QString>
#include "System.h"

class QSqlQuery;

class DB {
    QSqlDatabase db;

    bool error(QSqlQuery& query);

public:
    bool open(const QString& path = QStringLiteral("projects.db"));
    bool createTables();
    bool save(const System& system);
    bool load(System& system);
};
