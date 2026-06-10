#include "lecteurvue.h"
#include "LecteurCD.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    LecteurVue vue;
    LecteurCD *presentation = new LecteurCD();

    presentation->setVue(&vue);
    vue.setPresentation(presentation);
    vue.ordreMajControlesTiroirEtLecteur(presentation->getEtat());   // ou bien w.ordreMajControlesTiroirEtLecture(monLecteur->getEtat());
    vue.ordreMajInfosCd();
    vue.ordreMajInfosTitreEnCours();
    int volInt = static_cast<int>(presentation->getSortie()->volume()*100.00);
    vue.ordreMajVolume(volInt);
    vue.show();
    return a.exec();
}
