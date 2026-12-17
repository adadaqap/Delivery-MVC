#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QString>

class LoginDialog : public QDialog {
    Q_OBJECT

    QLineEdit* editUsuario_;
    QLineEdit* editClave_;
    QLabel* lblAyuda_;
    QPushButton* btnIngresar_;
    QPushButton* btnSalir_;
    QString usuarioValidado_;

private slots:
    void intentarIngresar();

public:
    explicit LoginDialog(QWidget* parent = nullptr);
    QString usuarioValidado() const { return usuarioValidado_; }
};

#endif // LOGINDIALOG_H
