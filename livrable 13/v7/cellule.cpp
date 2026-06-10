#include "cellule.h"
#include "LecteurCD.h"

Cellule::Cellule(LecteurCD* pLecteur, QObject *parent)
    : QObject{parent}, leLecteurCD(pLecteur)
{

    qDebug() << "Cellule::Construction début" << Qt::endl;
    // initialisation de la cellule
    etatMoteur = ARRET;
    player = new QMediaPlayer(this);
    player->setLoops(QMediaPlayer::Once);   // le lecteur se met par défaut en mode séquentiel
    qDebug() << "Cellule::Construction : tête de lecture (player) créée" << Qt::endl;

    if (getLeLecteurCD()->getLaCellule() == this)
    {
        qDebug() << "Cellule::Construction : liaison avec LecteurCD établie" << Qt::endl;
    } 
    qDebug() << "Cellule::Construction fin" << Qt::endl;
    QObject::connect(player, SIGNAL(positionChanged(qint64)), this, SLOT(playerPositionChanged(qint64)), Qt::QueuedConnection);
}

Cellule::~Cellule() {
    //delete player;
    player->~QMediaPlayer();
    qDebug() << "Destruction de la Cellule " << Qt::endl;
}

// getters - v4
//------------------------------
Cellule::UnEtatMoteurCellule Cellule::getEtatMoteur() {
    return etatMoteur;
}

QMediaPlayer *Cellule::getPlayer()
{
    return player;
}

LecteurCD *Cellule::getLeLecteurCD()
{
    return leLecteurCD;
}


// méthodes 'métier' et setters - v4
//------------------------------
void Cellule::demarrerLecture() {

    etatMoteur = MARCHE;
    player->play();
}

void Cellule::arreterLecture() {
    etatMoteur = ARRET;
    player->pause();
}

void Cellule::allerADebutMedia()
{
    player->setPosition(0);
}

void Cellule::setSource(const QString &source)
{
    getPlayer()->setSource(QUrl::fromLocalFile(source));
}

void Cellule::setPlayer(QMediaPlayer *pPlayer)
{
    player = pPlayer;
}

void Cellule::playerPositionChanged(qint64 pDuration)
{
    leLecteurCD->capterCellulePositionChanged(pDuration/1000);
}

void Cellule::setLecteurCD(LecteurCD *pLecteur)
{
    leLecteurCD = pLecteur;
}


