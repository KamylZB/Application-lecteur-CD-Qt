#ifndef LecteurCD_H
#define LecteurCD_H

#include <QObject>
#include <QDebug>
#include "cd.h"
#include "cellule.h"
#include "sortieson.h"
#include "tiroircd.h"
#include "database.h"
#include <QVariant>
#include <QSqlQuery>
#include <QtMath>


class LecteurVue;
class LecteurCD : public QObject
{
    Q_OBJECT
public:
    explicit LecteurCD(QObject *parent = nullptr);
    /* ---------
     * Lien avec la vue *
     * ------------------------------------------------*/
    LecteurVue* getVue();
    void setVue(LecteurVue* pVue);

    enum ETAT_LECTEUR{VIDE_ARRET,OUVERT_ARRET,CHARGE_ARRET,LECTURE,PAUSE};
    enum UnIndicateurDePeuplement {BD_NOK_CD_OK, BD_OK_CD_NOK, BD_OK_CD_OK};

public :
    /* ------------
     * méthodes déclenchées par des widgets de l'interface (= manipulation de l'utilisateur)
     * ----------------------------------------------------------------------------------*/


    void stop();
    void pause();
    void precedent();
    void suivant();
    void debut();
    void ouvrirTiroir();
    void fermerTiroir();
    void insererRetirerCD(std::string pDemande);
    void insererCD();
    void retirerCD();
    void pauseLecture();

    // activés par les widgets permettant à l'utilisateur de choisir le mode de lecture
    void modeBoucle();
    void modeSequentiel();
    void modeAleatoire();

    // activés par les widgets permettant à l'utilisateur de gérer le son
    void lire();
    void activerSon();
    void desactiverSon();
    void majVolume(int pVolume);

    /* -----------
     * méthodes déclenchées par des interactions avec des éléments de menu de l'interface
     * -----------------------------------------------------------------------------*/
    void definirDossierMedias(std::string pDossier);


    void capterCellulePositionChanged (int pPosition);

    /* -----------
     * Attributs de LecteurCD
     * -----------------------------*/

    void peuplerCD(Cd *pCD);
    void peuplerCD(Cd *pCD, UnIndicateurDePeuplement &indicPeuplement);

    /* -----------
     * Gets et Sets
     * -----------------------------*/

    Cellule* getLaCellule();

    SortieSon* getSortie();

    TiroirCD* getLeTiroirCD();

    ETAT_LECTEUR getEtat() const;

    void setEtat(ETAT_LECTEUR etatLec);

    //gets et sets de titreEnCours et rangTitreEnCours

    Titre* getTitreEnCours();

    void setTitreEnCours(Titre* titre);

    int getRangTitreEnCours();

    void setRangTitreEnCours(int rang);

    void initialiserInfosCD(Cd *pCD, QSqlQuery *pQuery);
    void ajouterInfosTitres(Cd *pCD, QSqlQuery *pQuery);


private:
    LecteurVue* laVue;
    std::string DOSSIER_MEDIAS = "I:/BUT_INFO/CDs/"; // lieu dépôt des fichiers médias
    Cd* cdCourant;
    Cellule cellule;
    SortieSon sortie;
    TiroirCD tiroir;
    ETAT_LECTEUR etat;
    Titre* titreEnCours;
    int rangTitreEnCours;


signals:
};

#endif // LecteurCD_H
