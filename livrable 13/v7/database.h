#ifndef DATABASE_H
#define DATABASE_H

#define DATABASE_NAME "S2.01"
#define CONNECT_TYPE "QODBC"

#include <QSqlDatabase>
#include <QSqlQueryModel>


class Database
{
public:

    Database();
    void closeDataBase();
    bool openDataBase();
    void interrogerBD();
private:
    QSqlDatabase mybd;

};

#endif // DATABASE_H
