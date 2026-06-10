#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <QSqlQueryModel>
#include"cd.h"
namespace Ui {
class Dialog;
}

class Dialog : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog(QSqlQueryModel *pModeleRequete, QWidget *parent = nullptr);
    ~Dialog();

    int getIdCD();
    void setIdCD(QString pIdCD);


private slots:
    void valider();
    void annuler();
    void elementClique(const QModelIndex& indexClique);
private:
    Ui::Dialog *ui;
};

#endif // DIALOG_H
