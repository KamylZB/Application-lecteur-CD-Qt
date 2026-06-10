#include "database.h"
#include <QSqlDatabase>

Database::Database() {}

void Database::closeDataBase()
{
    QSqlDatabase::removeDatabase(CONNECT_TYPE);
}

bool Database::openDataBase()
{
    mybd = QSqlDatabase::addDatabase(CONNECT_TYPE);
    mybd.setDatabaseName(DATABASE_NAME);
    return mybd.open();
}

void Database::interrogerBD()
{
    QString chaineRequeteListeCDs = QString("SELECT cd.id_cd, cd.intitule_cd, genre.intitule_genre, cd.nbTitres_cd ")
                                    + "FROM cd INNER JOIN genre ON cd.genreMusical_cd = genre.id_genre "
                                    + ";";
    // Exécuter la requête, récupérer ses résultats et les stocker dans queryModelCDs
    QSqlQueryModel* queryModelCDs = new QSqlQueryModel();
    queryModelCDs->setQuery(chaineRequeteListeCDs);
    //return queryModelCDs;
}
