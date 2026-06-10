#include "titre.h"
#include <QDebug>

Titre::Titre() {}

Titre::Titre(const string& pIntitule, unsigned short int pDuree, const string& pUrl)
    : intitule(pIntitule), duree(pDuree), url(pUrl){}

Titre::~Titre()
{ qDebug() << "Destruction du titre " << Qt::endl;}

// getters
//------------------------------
string Titre::getIntitule()
{
    return intitule;
}

unsigned short Titre::getDuree()
{
    return duree;
}

string Titre::getUrl()
{
    return url;
}

// setters
//------------------------------
void Titre::setIntitule(const string &pIntitule)
{
    intitule = pIntitule;
}

void Titre::setDuree(unsigned short pDuree)
{
    duree = pDuree;
}

void Titre::setUrl(const string &pUrl)
{
    url = pUrl;
}
