#include "AppTheme.h"
#include "LoginDialog.h"
#include "MainWindow.h"

#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setStyleSheet(AppTheme::obtenerEstiloGlobal());

    LoginDialog login;
    if (login.exec() != QDialog::Accepted) {
        return 0;
    }

    MainWindow w(login.usuarioValidado());
    w.show();
    return app.exec();
}
