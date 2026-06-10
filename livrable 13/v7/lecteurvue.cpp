#include "lecteurvue.h"
#include "ui_lecteurvue.h"
#include <QTime>

LecteurVue::LecteurVue(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::LecteurVue)
{
    ui->setupUi(this);
    QObject::connect(ui->bOuvrir, SIGNAL(clicked()), this, SLOT(ouvrirTiroir()));
    QObject::connect(ui->bFermer, SIGNAL(clicked()), this, SLOT(fermerTiroir()));
    QObject::connect(ui->bInserer, SIGNAL(clicked()), this, SLOT(demanderInserer()));

    QObject::connect(ui->bPreced, SIGNAL(clicked()), this, SLOT(precedent()));
    QObject::connect(ui->bGoDeb, SIGNAL(clicked()), this, SLOT(revenirDebut()));
    QObject::connect(ui->bPauseLecture, SIGNAL(clicked()), this, SLOT(lecturePause()));
    QObject::connect(ui->bStop, SIGNAL(clicked()), this, SLOT(stop()));
    QObject::connect(ui->bSuivant, SIGNAL(clicked()), this, SLOT(suivant()));



    QObject::connect(ui->actionQuitter, SIGNAL(triggered()), this, SLOT(demanderQuitter()));
    QObject::connect(ui->actionAProposDe, SIGNAL(triggered()), this, SLOT(demanderAPropos()));
    QObject::connect(ui->actionDossierRef, SIGNAL(triggered()), this, SLOT(demanderParametres()));

    QObject::connect(ui->bModeAuto, SIGNAL(clicked()), this, SLOT(changerModeLecture()));
    QObject::connect(ui->bModeNormal, SIGNAL(clicked()), this, SLOT(modeLectureNormal()));
    QObject::connect(ui->bPlus, SIGNAL(clicked()), this, SLOT(plusVolume()));
    QObject::connect(ui->bMoins, SIGNAL(clicked()), this, SLOT(moinsVolume()));


}

LecteurVue::~LecteurVue()
{
    delete ui;
}

void LecteurVue::setPresentation(LecteurCD *LecteurCD)
{
    maPresentation = LecteurCD;
}

void LecteurVue::ouvrirTiroir()
{
    maPresentation->ouvrirTiroir();
}

void LecteurVue::fermerTiroir()
{
    maPresentation->fermerTiroir();
}

void LecteurVue::precedent()
{
    maPresentation->precedent();

}

void LecteurVue::revenirDebut()
{
    maPresentation->debut();
}

void LecteurVue::lecturePause()
{
    maPresentation->pauseLecture();
}

void LecteurVue::stop()
{
    maPresentation->stop();
}

void LecteurVue::suivant()
{
    maPresentation->suivant();
}

void LecteurVue::quitter()
{
    qDebug() << " LecteurVue : bouton <quitter> cliqué" << Qt ::endl ;
}

void LecteurVue::demanderAPropos()
{
    qDebug() << " LecteurVue : bouton <a propos de> cliqué" << Qt ::endl ;
}

void LecteurVue::demanderParametres()
{
    maPresentation->definirDossierMedias("Dossier");

}
void LecteurVue::demanderQuitter()
{
    qDebug() << " LecteurVue : bouton <Quitter> cliqué" << Qt ::endl ;

}

void LecteurVue::changerModeLecture()
{
    maPresentation->modeAleatoire();

}

void LecteurVue::modeLectureNormal()
{
    maPresentation->modeSequentiel();

}

void LecteurVue::plusVolume()
{
    maPresentation->majVolume(10);

}

void LecteurVue::moinsVolume()
{
    maPresentation->majVolume(-10);

}

void LecteurVue::demanderInserer()
{
    maPresentation->insererRetirerCD("Clic bouton");
}

void LecteurVue::ordreMajDureeTitreEnCours(int pDuree)
{
    //text duree max
    ui->tempstot->setText(QString::number(pDuree));
    //pour afficher au format hh:mm:ss
    QString strDuree;
    QTime duree ((pDuree/3600)%60, (pDuree/60)%60, pDuree%60, (pDuree*1000)%1000);
    QString format = "mm:ss";
    strDuree = duree.toString(format);
    ui->progression->setText(strDuree);

}

void LecteurVue::ordreMajInfosTitreEnCours(string pIntitule, int pRang)
{
    if(pRang == constantes::PAS_DE_TITRE)
    {
        ui->labTitreNbCour->setText(QString::fromStdString("--"));
    }
    else
    {
        ui->labTitreNbCour->setText(QString::number(pRang));
    }
    ui->labTitreNom->setText(QString::fromStdString(pIntitule));
}

void LecteurVue::ordreMajControlesTiroirEtLecteur(LecteurCD::ETAT_LECTEUR pEtat)
{
    switch (pEtat) {
    case LecteurCD::VIDE_ARRET :
        //Tiroir et CD
        ui->bOuvrir->setEnabled(true);
        ui->bInserer->setEnabled(false);
        ui->bFermer->setEnabled(false);
        //lecteur
        ui->bPauseLecture->setEnabled(false);
        ui->bStop->setEnabled(false);
        ui->bGoDeb->setEnabled(false);
        ui->bSuivant->setEnabled(false);
        ui->bPreced->setEnabled(false);
        break;
    case LecteurCD::OUVERT_ARRET :
        //Tiroir et CD
        ui->bOuvrir->setEnabled(false);
        ui->bInserer->setEnabled(true);
        ui->bFermer->setEnabled(true);
        //lecteur
        ui->bPauseLecture->setEnabled(false);
        ui->bStop->setEnabled(false);
        ui->bGoDeb->setEnabled(false);
        ui->bSuivant->setEnabled(false);
        ui->bPreced->setEnabled(false);
        break;
    case LecteurCD::CHARGE_ARRET :
        //Tiroir et CD
        ui->bOuvrir->setEnabled(true);
        ui->bInserer->setEnabled(false);
        ui->bFermer->setEnabled(false);
        //lecteur
        ui->bPauseLecture->setEnabled(true);
        ui->bStop->setEnabled(false);
        ui->bGoDeb->setEnabled(true);
        ui->bSuivant->setEnabled(true);
        ui->bPreced->setEnabled(true);
        break;
    case LecteurCD::PAUSE :
        //Tiroir et CD
        ui->bOuvrir->setEnabled(true);
        ui->bInserer->setEnabled(false);
        ui->bFermer->setEnabled(false);
        //lecteur
        ui->bPauseLecture->setEnabled(true);
        ui->bStop->setEnabled(true);
        ui->bGoDeb->setEnabled(true);
        ui->bSuivant->setEnabled(true);
        ui->bPreced->setEnabled(true);
        break;
    case LecteurCD::LECTURE :
        //Tiroir et CD
        ui->bOuvrir->setEnabled(true);
        ui->bInserer->setEnabled(false);
        ui->bFermer->setEnabled(false);
        //lecteur
        ui->bPauseLecture->setEnabled(true);
        ui->bStop->setEnabled(true);
        ui->bGoDeb->setEnabled(true);
        ui->bSuivant->setEnabled(true);
        ui->bPreced->setEnabled(true);
        break;
    default:
        break;
    }
}




void LecteurVue::ordreMajInfosCd(string pIntitule, string pPochette, string pGenre, int pDuree, int pNbTitres)
{
    // Maj des infos sur le CD
    ui->labNomAlbum->setText(QString::fromStdString(pIntitule));
    ui->labImage->setPixmap(QPixmap(QString::fromUtf8(pPochette)));
    ui->labImage->setAlignment(Qt::AlignCenter);
    ui->labGenre->setText(QString::fromStdString(pGenre));

    QString strDuree;
    QTime duree ((pDuree/3600)%60,(pDuree/60)%60,pDuree%60, (pDuree*1000)%1000);
    QString format = "mm:ss";

    strDuree= duree.toString(format);
    ui->labHautTitresDuree->setText(strDuree);

    ui->labNbTitresCD->setText(QString::number(pNbTitres));
}
void LecteurVue::ordreMajControleInsertionRetraitCD(string pLabel)
{
    ui->bInserer->setText(QString::fromStdString(pLabel));
}

void LecteurVue::ordreMajProgression(int pPosition)
{
    // mise à jour position du curseur sur le slider
    ui->barProgression->setValue(pPosition);

    // affichage numérique de la durée en mm:ss
    QString strPosition;
    QTime position ((pPosition/3600)%60,(pPosition/60)%60,pPosition%60, (pPosition*1000)%1000);
    QString format = "mm:ss";
    strPosition = position.toString(format);
    ui->progression->setText(strPosition);
}

void LecteurVue::ordreMajVolume(int pVolume)
{
    ui->labVolume->setText(QString::number(pVolume));
}

void LecteurVue::ordreOuvertureDialogue(QSqlQueryModel *pModeleRequete, int &pIdCD)
{
    // Créer une fenêtre de dialogue
    dlg = new Dialog(pModeleRequete, this);

    // Ouvrir la fenêtre et récupérer la réponse (valider/annuler) de l'utilisateur
    int reponse = dlg -> exec();

    // Traiter la réponse
    pIdCD = 0 ;         // par défaut, c'est Annulé
    if (reponse == QDialog::Accepted)
    {
        pIdCD = dlg->getIdCD();        // mise à jour si Accepté
    }
}

