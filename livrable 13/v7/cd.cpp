#include "cd.h"
#include <QDebug>


Cd::Cd(){}


Cd::~Cd() {}


string Cd::getIntitule() {
    return intitule;
}

string Cd::getPochette() {
    return pochette;
}

string Cd::getGenre() {
    return genre;
}

unsigned int Cd::getNbTitres() {
    return nbTitres;
}

unsigned int Cd::getDuree() {
    return duree;
}

Titre Cd::getTitre(unsigned int pIndice) {
    if (pIndice < nbTitres) {
        return titres[pIndice];
    }
    return Titre();
}

Titre* Cd::getTitres() {
    return titres;
}

void Cd::setIntitule(const string& pIntitule) {
    intitule = pIntitule;
}
void Cd::setPochette(const string& pPochette) {
    pochette = pPochette;
}
void Cd::setGenre(const string& pGenre) {
    genre = pGenre;
}
void Cd::setNbTitres(unsigned int pNbTitres) {
    nbTitres = pNbTitres;
}
void Cd::setDuree(unsigned int pDuree) {
    duree = pDuree;
}

void Cd::ajouterTitre(const string& pIntitule, unsigned int pDuree, const string& pUrl) {
    titres[nbTitres] = Titre(pIntitule, pDuree, pUrl);
    nbTitres++;
}

void Cd::enleverTitre(unsigned int pIndice) {
    for (unsigned int i = pIndice; i < nbTitres - 1; ++i) {
        titres[i] = titres[i + 1];
    }
    nbTitres--;
}