#ifndef LECTEURVUE_H
#define LECTEURVUE_H

#include <QMainWindow>
#include "LecteurCD.h"
#include "dialog.h"

QT_BEGIN_NAMESPACE
namespace Ui {class LecteurVue;}
QT_END_NAMESPACE

class LecteurCD;
class LecteurVue : public QMainWindow
{   Q_OBJECT

public:
    LecteurVue(QWidget *parent = nullptr);
    ~LecteurVue();

    void setPresentation(LecteurCD *LecteurCD);

private slots:
    void ouvrirTiroir();
    void fermerTiroir();
    void precedent();
    void revenirDebut();
    void lecturePause();
    void stop();
    void suivant();
    void quitter();
    void demanderAPropos();
    void demanderParametres();
    void demanderQuitter();
    void changerModeLecture();
    void modeLectureNormal();
    void plusVolume();
    void moinsVolume();
    void demanderInserer();
public:
    void ordreMajInfosCd(string pIntitule= "PAS DE CD", string pPochette="", string pGenre ="", int pDuree=0, int pNbTitres=0);
    void ordreMajDureeTitreEnCours(int pDuree);
    void ordreMajInfosTitreEnCours(string pIntitule = "", int pRang=constantes::PAS_DE_TITRE);
    void ordreMajControlesTiroirEtLecteur(LecteurCD::ETAT_LECTEUR pEtat);
    void ordreMajControleInsertionRetraitCD(string pLabel);
    void ordreMajProgression(int pPosition);
    void ordreMajVolume(int pVolume);
    void ordreOuvertureDialogue(QSqlQueryModel *pModeleRequete, int& pIdCD);


private:
    Ui::LecteurVue *ui;
    LecteurCD * maPresentation;
    Dialog *dlg;

};
#endif // LECTEURVUE_H
