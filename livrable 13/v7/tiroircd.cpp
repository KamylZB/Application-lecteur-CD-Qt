#include "LecteurCD.h"
#include "tiroircd.h"
#include <QDebug>

TiroirCD::TiroirCD(LecteurCD *pLecteur, QObject *parent)
    : QObject{parent}, leLecteurCD(pLecteur)
{
    qDebug() << "TiroirCD::Construction début :" << Qt::endl;
    retirerCD();        // initialise leCD
    fermer();           // initialise etatOuverture
    qDebug() << "TiroirCD::Construction fin : un tiroir a été construit VIDE et FERME" << Qt::endl;

    if (getLeLecteurCD()->getLeTiroirCD() == this)
    {
        qDebug() << "TiroirCD::Construction fin : liaison avec LecteurCD établie" << Qt::endl;
    }
}

TiroirCD::~TiroirCD()
{
    delete leCD;
    qDebug() << "TiroirCD::Destruction du tiroirCD après la destruction d'un éventuel CD" << Qt::endl;
}

// getters
//------------------------------
TiroirCD::UnEtatOuverture TiroirCD::getEtatOuverture()
{
    return etatOuverture;
}

TiroirCD::UnEtatOccupation TiroirCD::getEtatOccupation() {
    return ((leCD==nullptr)?VIDE:OCCUPE);
}

LecteurCD *TiroirCD::getLeLecteurCD()
{
    return leLecteurCD;
}

Cd *TiroirCD::getLeCD()
{
    return leCD;
}

// setters
//------------------------------
void TiroirCD::ouvrir() {
    etatOuverture = OUVERT;

}

void TiroirCD::fermer() {
    etatOuverture = FERME;
}

void TiroirCD::insererCD(Cd *pCD) {
    leCD = pCD;
    qDebug() << "TiroirCD::insererCD())" << Qt::endl;
    if (getEtatOccupation() == OCCUPE)
    {
        qDebug() << "TiroirCD::insererCD() : leTiroirCD est OCCUPE, voici ses titres :" << Qt::endl;
        for (unsigned int i = 0; i < leCD->getNbTitres(); i++) {
            qDebug() << leCD->getTitre(i).getUrl() << Qt::endl;
        }
    }

}

void TiroirCD::retirerCD() {
    delete leCD;
    leCD = nullptr;
    qDebug() << "TiroirCD::retirerCD()" << Qt::endl;
}

void TiroirCD::setLeLecteurCD (LecteurCD *pLecteur)  {
    leLecteurCD = pLecteur;
}
