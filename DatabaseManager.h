#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include "ModeloDelivery.h"
#include "sqlite3.h"
#include <string>

using namespace std;

class DatabaseManager {
    sqlite3* db_ = nullptr;
    string rutaDb_;

    bool ejecutarSql(const string& sql, string* errOut = nullptr) const;
    bool inicializarTablas();

public:
    explicit DatabaseManager(string rutaDb = "delivery.db");
    ~DatabaseManager();

    bool abrir();
    void cerrar();
    bool estaAbierta() const { return db_ != nullptr; }

    bool guardarTodo(const SistemaDelivery& s, string* errorMsg = nullptr);
    bool cargarTodo(SistemaDelivery& s, string* errorMsg = nullptr);
};

#endif // DATABASEMANAGER_H
