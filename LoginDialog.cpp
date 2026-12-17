#include "LoginDialog.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QVBoxLayout>

LoginDialog::LoginDialog(QWidget* parent) : QDialog(parent) {
    setWindowTitle("Acceso - Delivery Puno MVC");
    setMinimumWidth(380);

    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(18, 18, 18, 18);

    auto* lblTitulo = new QLabel("Delivery Puno", this);
    lblTitulo->setStyleSheet("font-size: 20px; font-weight: bold; color: #FF5A36; background: transparent;");
    lblTitulo->setAlignment(Qt::AlignCenter);

    auto* lblSub = new QLabel("Sistema de Gestion de Entregas y Rastreo GPS", this);
    lblSub->setStyleSheet("color: #64748B; margin-bottom: 6px; background: transparent;");
    lblSub->setAlignment(Qt::AlignCenter);

    auto* formLayout = new QFormLayout();
    editUsuario_ = new QLineEdit(this);
    editUsuario_->setPlaceholderText("admin o operador");
    editClave_ = new QLineEdit(this);
    editClave_->setEchoMode(QLineEdit::Password);
    editClave_->setPlaceholderText("1234 o puno2026");

    formLayout->addRow("Usuario:", editUsuario_);
    formLayout->addRow("Contrasena:", editClave_);

    lblAyuda_ = new QLabel("Demo: <b>admin</b> / <b>1234</b> o <b>operador</b> / <b>puno2026</b>", this);
    lblAyuda_->setObjectName("BadgeInfo");
    lblAyuda_->setWordWrap(true);

    auto* btnLayout = new QHBoxLayout();
    btnIngresar_ = new QPushButton("Ingresar", this);
    btnSalir_ = new QPushButton("Salir", this);
    btnSalir_->setProperty("secondary", true);
    btnLayout->addStretch();
    btnLayout->addWidget(btnIngresar_);
    btnLayout->addWidget(btnSalir_);

    mainLayout->addWidget(lblTitulo);
    mainLayout->addWidget(lblSub);
    mainLayout->addLayout(formLayout);
    mainLayout->addWidget(lblAyuda_);
    mainLayout->addLayout(btnLayout);

    connect(btnIngresar_, &QPushButton::clicked, this, &LoginDialog::intentarIngresar);
    connect(btnSalir_, &QPushButton::clicked, this, &QDialog::reject);
}

void LoginDialog::intentarIngresar() {
    const QString u = editUsuario_->text().trimmed();
    const QString p = editClave_->text();

    if ((u == "admin" && p == "1234") || (u == "operador" && p == "puno2026")) {
        usuarioValidado_ = u;
        accept();
    } else {
        QMessageBox::warning(this, "Error de acceso",
                             "Usuario o contrasena incorrectos.\nUsa admin / 1234 u operador / puno2026.");
    }
}
