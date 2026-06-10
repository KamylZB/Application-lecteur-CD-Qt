#include "LecteurCD.h"
#include "lecteurvue.h"

LecteurCD::LecteurCD(QObject *parent)
    : QObject{parent}, cellule(this, this), sortie(this), tiroir(this, this)
{
    cdCourant = new Cd();

    setEtat(VIDE_ARRET);
    sortie.setVolume(0.8);
    cellule.getPlayer()->setAudioOutput(&sortie);
    sortie.activerSon();

    setTitreEnCours(nullptr);
    setRangTitreEnCours(constantes::PAS_DE_TITRE);


    qDebug() << "Intitulé : " << QString::fromStdString(cdCourant->getIntitule());
    qDebug() << "Pochette : " << QString::fromStdString(cdCourant->getPochette());
    qDebug() << "Nombre de titres : " << cdCourant->getNbTitres();
}

LecteurVue *LecteurCD::getVue()
{
    return laVue;
}

void LecteurCD::setVue(LecteurVue *pVue)
{
    laVue = pVue;
}

void LecteurCD::lire()
{
   switch(this->getEtat()){
    case VIDE_ARRET:break;
    case OUVERT_ARRET:break;
    case LECTURE:break;
    case CHARGE_ARRET:
    case PAUSE:
        // instructions métier
        getLaCellule()->demarrerLecture();
        // changement d'état
        setEtat(LECTURE);
        // ordres à destination de la Vue
        laVue->ordreMajControlesTiroirEtLecteur(this->getEtat());
        break;
    default:break;
    }
}

void LecteurCD::stop()
{
    qDebug() << "LecteurCD : bouton stop cliqué" << Qt ::endl;
}

void LecteurCD::pause()
{
    switch (this->getEtat()) {
    case VIDE_ARRET : break;
    case OUVERT_ARRET : break;
    case LECTURE :
    {
        int positionTeteDeLecture = static_cast<int>(getLaCellule()->getPlayer()->position());
        // position de la tete de lecture sur le média en cours

        if (!(getRangTitreEnCours() == 1 && positionTeteDeLecture == 0))
        // on n'est pas en début de titre de rang 1 --> on reste en PAUSE
        {
            /// action_K
            // actions métier
            getLaCellule()->arreterLecture();

            // changement d'état
            setEtat(PAUSE);

            // maj interface
            laVue->ordreMajControlesTiroirEtLecteur(this->getEtat());
        }
        else
        // on est en début de titre de rang 1 --> on passe en CHARGE_ARRET
        {
            /// action_F
            // arrêter le moteur
            getLaCellule()->arreterLecture();   // moteur en ARRET

            // puis ation_HBis
            // Changer de titre courant : passer au titre de rang 1
            setTitreEnCours(&(getLeTiroirCD()->getLeCD()->getTitre(0)));          // indice 0
            setRangTitreEnCours(1);                                                                // l'élément d'indice 0 occupe le rang 1

            // Charger le titre courant dans le player
            QString urlFichier = QString::fromStdString(DOSSIER_MEDIAS + getTitreEnCours()->getUrl());
            getLaCellule()->setSource(urlFichier);

            // placer la tête de lecture en début de média
            getLaCellule()->allerADebutMedia();

            /// Changer d'état
            setEtat(CHARGE_ARRET);

            /// maj interface

            // maj infos du titre
            laVue->ordreMajInfosTitreEnCours(getTitreEnCours()->getIntitule(), getRangTitreEnCours()+1);
            laVue->ordreMajDureeTitreEnCours(getTitreEnCours()->getDuree());
            // maj contrôles
            laVue->ordreMajControlesTiroirEtLecteur(this->getEtat());
            // maj barre détat
        }
        break;
    }
    case CHARGE_ARRET : break;
    case PAUSE : break;

    default : break;
    }
}

void LecteurCD::precedent()
{
    qDebug() << "LecteurCD : bouton precedent cliqué" << Qt ::endl;
}

void LecteurCD::suivant()
{
    qDebug() << "LecteurCD : bouton suivant cliqué" << Qt ::endl;
}

void LecteurCD::debut()
{
    qDebug() << "LecteurCD : bouton debut cliqué" << Qt ::endl;
}

void LecteurCD::ouvrirTiroir()
{
    const QString PAS_DE_MEDIA_SOURCE = QString::fromStdString("");
    switch (this->getEtat())
    {
    case VIDE_ARRET:
        // instructions métier
        getLeTiroirCD()->ouvrir();

        // changement d'état
        setEtat(OUVERT_ARRET);

        // ordres à destination de la Vue
        laVue->ordreMajControlesTiroirEtLecteur(this->getEtat());

        break;
    case OUVERT_ARRET: break;
    case LECTURE: break;
    case CHARGE_ARRET:
        // instructions métier
        getLeTiroirCD()->ouvrir();

        // changement d'état
        setEtat(OUVERT_ARRET);

        // ordres à destination de la Vue
        laVue->ordreMajControlesTiroirEtLecteur(this->getEtat());
        break;
    case PAUSE:
        break;
    default : break;
    }
}

void LecteurCD::fermerTiroir()
{
    switch (this->getEtat())
    {
    case VIDE_ARRET: break;
    case OUVERT_ARRET:
        if(getLeTiroirCD()->getEtatOccupation() == TiroirCD::OCCUPE)
        {
            /// instructions métier
            getLeTiroirCD()->fermer();

            // Définir le premier titre du CD (de rang 0) comme titre courant,
            setRangTitreEnCours(0);
            Titre* t = &(getLeTiroirCD()->getLeCD()->getTitres()[0]);
            setTitreEnCours(t);

            // Charger le titre courant dans le player
            QString urlFichier = QString::fromStdString(DOSSIER_MEDIAS + getTitreEnCours()->getUrl());
            getLaCellule()->setSource(urlFichier);

            // placer la tête de lecture en début de média
            getLaCellule()->allerADebutMedia();

            /// changer d'état
            setEtat(CHARGE_ARRET);

            /// MAj de l'interface
            laVue->ordreMajInfosTitreEnCours(getTitreEnCours()->getIntitule(), getRangTitreEnCours()+1);
            laVue->ordreMajDureeTitreEnCours(getTitreEnCours()->getDuree());
            laVue->ordreMajControlesTiroirEtLecteur(this->getEtat());
        }
        else
        {
            /// instructions métier
            getLeTiroirCD()->fermer();

                /// changer d'état
                setEtat(VIDE_ARRET);

            /// MAj de l'interface
            laVue->ordreMajInfosCd();
            laVue->ordreMajInfosTitreEnCours();
            laVue->ordreMajDureeTitreEnCours(0);
            laVue->ordreMajControlesTiroirEtLecteur(this->getEtat());


        }
        break;
    case LECTURE: break;
    case CHARGE_ARRET: break;
    case PAUSE: break;
    default : break;
    }
}

void LecteurCD::insererRetirerCD(std::string pDemande)
{
    if (getLeTiroirCD()->getEtatOccupation() == TiroirCD::VIDE) {
        insererCD();
    } else {
        retirerCD();
        std::string banane = pDemande;
    }
}

void LecteurCD::insererCD()
{
    switch (this->getEtat()) {
    case VIDE_ARRET : break;
    case OUVERT_ARRET :

        if (getLeTiroirCD()->getEtatOccupation() == TiroirCD::VIDE) {
            Cd* leCD = new Cd();
            UnIndicateurDePeuplement indicPeuplement;
            peuplerCD (leCD,indicPeuplement);
            if (indicPeuplement == BD_NOK_CD_OK
                || indicPeuplement == BD_OK_CD_OK)
            {
                getLeTiroirCD()->insererCD(leCD);
                string sUrlFichier = DOSSIER_MEDIAS + getLeTiroirCD()->getLeCD()->getPochette();
                laVue->ordreMajInfosCd(getLeTiroirCD()->getLeCD()->getIntitule(),
                                       sUrlFichier,
                                       getLeTiroirCD()->getLeCD()->getGenre(),
                                       getLeTiroirCD()->getLeCD()->getDuree(),
                                       getLeTiroirCD()->getLeCD()->getNbTitres()
                                       );
                laVue->ordreMajControleInsertionRetraitCD("Retirer");
            }
            else
            {
                delete leCD;
            }
            laVue->ordreMajControlesTiroirEtLecteur(this->getEtat());
        }
        break;
    case LECTURE : break;
    case CHARGE_ARRET : break;
    case PAUSE : break;
    default : break;
    }



}


void LecteurCD::retirerCD()
{
    switch (this->getEtat()) {
    case VIDE_ARRET : break;
    case OUVERT_ARRET :
        if (getLeTiroirCD()->getEtatOccupation() == TiroirCD::OCCUPE) {

            /// instructions métier
            // Retirer le CD du tiroir (assurez-vous d'avoir une méthode retirerCD() ou vider() dans TiroirCD)
            getLeTiroirCD()->retirerCD();

            /// changer d'état
            // pas de changement d'état (le lecteur reste OUVERT_ARRET)

            /// MAj de l'interface
            // On vide les informations du CD sur l'interface (en utilisant la méthode sans paramètres)
            laVue->ordreMajInfosCd();

            // On remet à zéro les infos du titre en cours au cas où
            laVue->ordreMajInfosTitreEnCours();
            laVue->ordreMajDureeTitreEnCours(0);

            // Le bouton doit maintenant proposer d'insérer un CD
            laVue->ordreMajControleInsertionRetraitCD("Insérer");

            // mettre à jour les boutons de contrôle de Tiroir-CD et Lecture
            laVue->ordreMajControlesTiroirEtLecteur(this->getEtat());
            qDebug() << "LecteurCD : bouton retirerCD cliqué" << Qt ::endl;
        }
        break;
    case LECTURE : break;
    case CHARGE_ARRET : break;
    case PAUSE : break;
    default : break;
    }

}

void LecteurCD::pauseLecture()
{
    qDebug()<< "void LecteurCD::pauseLecture()" << Qt::endl;
    switch (this->getEtat()) {
    case VIDE_ARRET : break;
    case OUVERT_ARRET :break;
    case LECTURE :
        pause();
        break;
    case CHARGE_ARRET :
    case PAUSE :
        lire();
        break;
    default : break;
    }
}

void LecteurCD::modeBoucle()
{
    qDebug() << "LecteurCD : bouton modeBoucle cliqué" << Qt ::endl;
}

void LecteurCD::modeSequentiel()
{
    qDebug() << "LecteurCD : bouton modeSequentiel cliqué" << Qt ::endl;
}

void LecteurCD::modeAleatoire()
{
    qDebug() << "LecteurCD : bouton modeAleatoire cliqué" << Qt ::endl;
}

void LecteurCD::activerSon()
{
    // action métier
    sortie.activerSon();
}

void LecteurCD::desactiverSon()
{
    qDebug() << "LecteurCD : bouton desactiverSon cliqué" << Qt ::endl;
}

void LecteurCD::majVolume(int pVolume)
{
    float fVolume = sortie.volume() + (static_cast<float>(pVolume) / 100.00f);

    if (fVolume > 1.0f) {
        fVolume = 1.0f;
    }
    if (fVolume < 0.0f) {
        fVolume = 0.0f;
    }

    sortie.setVolume(fVolume);

    // --- CORRECTION ICI : on utilise qRound au lieu de static_cast<int> ---
    laVue->ordreMajVolume(qRound(fVolume * 100.0f));
}

void LecteurCD::definirDossierMedias(std::string pDossier)
{
    qDebug() << "LecteurCD : bouton definirDossierMedias cliqué" << Qt ::endl;
}

void LecteurCD::capterCellulePositionChanged(int pPosition)
{
    laVue->ordreMajProgression(pPosition);
}

void LecteurCD::peuplerCD(Cd *pCD)
{
    pCD->ajouterTitre( "RossBugden-Notturno", 155, "titres/titre_01_RossBugden-Notturno.mp3");
    pCD->ajouterTitre( "LCE2C-RiversideII", 224, "titres/titre_02_LCE2C-RiversideII.mp3");
    pCD->ajouterTitre( "ZeroProject-PassMeBy", 204, "titres/titre_03_ZeroProject-PassMeBy.mp3");
    pCD->ajouterTitre( "NovaNoma-Gaia", 205, "titres/titre_04_NovaNoma-Gaia.mp3");
    pCD->setNbTitres(4);
    pCD->setDuree(788);
    pCD->setIntitule("Zero Project  - Whispering Iceland");
    pCD->setPochette("pochettes/pochette_cd01.jpg");
    pCD->setGenre("Pop");

    /* Pour vérification */
    for (unsigned int i = 0; i < pCD->getNbTitres(); i++)
    {
        qDebug() << pCD->getTitres()[i].getIntitule() << Qt::endl;
    }
}

void LecteurCD::peuplerCD(Cd *pCD, UnIndicateurDePeuplement &pIndicPeuplement)
{
    Database maBase;
    if (maBase.openDataBase())
    {
        QString chaineRequeteListeCDs = QString("SELECT cd.id_cd, cd.intitule_cd, genre.intitule_genre, cd.nbTitres_cd ")
                                        + "FROM cd INNER JOIN genre ON cd.genreMusical_cd = genre.id_genre;";
        QSqlQueryModel* queryModelCDs = new QSqlQueryModel();
        queryModelCDs->setQuery(chaineRequeteListeCDs);

        int id = 0;
                laVue->ordreOuvertureDialogue(queryModelCDs, id);
                if (id > 0) {
            pIndicPeuplement = BD_OK_CD_OK;
            QString chaineRequeteCD = QString("SELECT cd.id_cd, cd.intitule_cd, genre.intitule_genre, cd.dureeTotale_cd, cd.pochette_cd, cd.nbTitres_cd ")
                          + "FROM cd INNER JOIN genre ON cd.genreMusical_cd = genre.id_genre "
                          + "WHERE cd.id_cd = " + QString::number(id) + ";";
            QSqlQuery requeteCD(chaineRequeteCD);
            initialiserInfosCD(pCD, &requeteCD);
            QString chaineRequeteTitres = QString("SELECT titre.intitule_titre, titre.duree_titre, titre.media_titre, cd_titre.rang ")
                              + "FROM cd INNER JOIN genre ON cd.genreMusical_cd = genre.id_genre "
                              + "INNER JOIN cd_titre ON cd.id_cd = cd_titre.id_cd "
                              + "INNER JOIN titre ON cd_titre.id_titre = titre.id_titre "
                              + "WHERE cd.id_cd = " + QString::number(id) + " "
                              + "ORDER BY cd_titre.rang;";
            QSqlQuery requeteTitres(chaineRequeteTitres);
            ajouterInfosTitres(pCD, &requeteTitres);
        } else {
            pIndicPeuplement = BD_OK_CD_NOK;
        }
                maBase.closeDataBase();
        delete queryModelCDs;
    }
    else
    {
        peuplerCD(pCD);
        pIndicPeuplement = BD_NOK_CD_OK;
        qDebug() << "Erreur BDD : Ouverture impossible, passage en mode dégradé.";
    }
}

Cellule* LecteurCD::getLaCellule()
{
    return &cellule;
}



SortieSon* LecteurCD::getSortie()
{
    return &sortie;
}



TiroirCD* LecteurCD::getLeTiroirCD()
{
    return &tiroir;
}

LecteurCD::ETAT_LECTEUR LecteurCD::getEtat() const
{
    return etat;
}

void LecteurCD::setEtat(ETAT_LECTEUR etatLec)
{
    etat = etatLec;
}

Titre *LecteurCD::getTitreEnCours()
{
    return titreEnCours;
}

void LecteurCD::setTitreEnCours(Titre *titre)
{
    titreEnCours = titre;
}

int LecteurCD::getRangTitreEnCours()
{
    return rangTitreEnCours;
}

void LecteurCD::setRangTitreEnCours(int rang)
{
    rangTitreEnCours = rang;
}

void LecteurCD::initialiserInfosCD(Cd *pCD, QSqlQuery *pQuery)
{
    for (int i = 0; pQuery->next(); i++)
    {
        pCD->setIntitule(pQuery->value(1).toString().toStdString());
        pCD->setGenre(pQuery->value(2).toString().toStdString());
        pCD->setDuree(pQuery->value(3).toString().toInt());
        pCD->setPochette(pQuery->value(4).toString().toStdString());
        // pCD->NbTitres()     Sera calculé plus bas lors du chargement des titres

    }
}

void LecteurCD::ajouterInfosTitres(Cd *pCD, QSqlQuery *pQuery)
{
    for(int i = 0; pQuery->next(); i++)
    {
        pCD->ajouterTitre(pQuery->value(0).toString().toStdString(),       // intitule
                          pQuery->value(1).toString().toInt(),                             // duree
                          pQuery->value(2).toString().toStdString()                  // chemin accès relatif par rapport à LecteurCD::DOSSIER_MEDIAS
                          );
    }
}


