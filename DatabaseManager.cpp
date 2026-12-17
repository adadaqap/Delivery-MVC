#include "DatabaseManager.h"

#include <vector>

DatabaseManager::DatabaseManager(string rutaDb) : rutaDb_(move(rutaDb)) {}

DatabaseManager::~DatabaseManager() {
    cerrar();
}

bool DatabaseManager::ejecutarSql(const string& sql, string* errOut) const {
    if (!db_) {
        if (errOut) *errOut = "Base de datos no inicializada.";
        return false;
    }
    char* errMsg = nullptr;
    int rc = sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        if (errOut) *errOut = errMsg ? errMsg : sqlite3_errmsg(db_);
        if (errMsg) sqlite3_free(errMsg);
        return false;
    }
    return true;
}

bool DatabaseManager::abrir() {
    if (db_) return true;
    if (sqlite3_open(rutaDb_.c_str(), &db_) != SQLITE_OK) {
        cerrar();
        return false;
    }
    ejecutarSql("PRAGMA foreign_keys = ON;");
    return inicializarTablas();
}

void DatabaseManager::cerrar() {
    if (db_) {
        sqlite3_close(db_);
        db_ = nullptr;
    }
}

bool DatabaseManager::inicializarTablas() {
    const string sql = R"(
        CREATE TABLE IF NOT EXISTS negocios (
            id INTEGER PRIMARY KEY,
            nombre TEXT NOT NULL,
            lat REAL NOT NULL,
            lon REAL NOT NULL
        );
        CREATE TABLE IF NOT EXISTS items_menu (
            id INTEGER PRIMARY KEY,
            negocio_id INTEGER NOT NULL,
            nombre TEXT NOT NULL,
            precio REAL NOT NULL,
            FOREIGN KEY(negocio_id) REFERENCES negocios(id) ON DELETE CASCADE
        );
        CREATE TABLE IF NOT EXISTS clientes (
            id INTEGER PRIMARY KEY,
            nombre TEXT NOT NULL,
            lat REAL NOT NULL,
            lon REAL NOT NULL
        );
        CREATE TABLE IF NOT EXISTS mensajeros (
            id INTEGER PRIMARY KEY,
            nombre TEXT NOT NULL,
            lat REAL NOT NULL,
            lon REAL NOT NULL,
            vehiculo_tipo TEXT NOT NULL,
            placa TEXT NOT NULL,
            disponible INTEGER NOT NULL
        );
        CREATE TABLE IF NOT EXISTS ordenes (
            id INTEGER PRIMARY KEY,
            cliente_id INTEGER NOT NULL,
            negocio_id INTEGER NOT NULL,
            mensajero_id INTEGER NOT NULL,
            distancia_km REAL NOT NULL,
            tarifa REAL NOT NULL,
            estado INTEGER NOT NULL
        );
        CREATE TABLE IF NOT EXISTS lineas_orden (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            orden_id INTEGER NOT NULL,
            item_id INTEGER NOT NULL,
            nombre TEXT NOT NULL,
            cantidad INTEGER NOT NULL,
            precio REAL NOT NULL,
            FOREIGN KEY(orden_id) REFERENCES ordenes(id) ON DELETE CASCADE
        );
    )";
    return ejecutarSql(sql);
}

bool DatabaseManager::guardarTodo(const SistemaDelivery& s, string* errorMsg) {
    if (!db_ && !abrir()) {
        if (errorMsg) *errorMsg = "No se pudo abrir la base de datos SQLite3.";
        return false;
    }

    if (!ejecutarSql("BEGIN TRANSACTION;", errorMsg)) return false;

    const string limpiarSql = R"(
        DELETE FROM lineas_orden;
        DELETE FROM ordenes;
        DELETE FROM items_menu;
        DELETE FROM negocios;
        DELETE FROM clientes;
        DELETE FROM mensajeros;
    )";
    if (!ejecutarSql(limpiarSql, errorMsg)) {
        ejecutarSql("ROLLBACK;");
        return false;
    }

    sqlite3_stmt* stmt = nullptr;

    // 1. Negocios e ítems de menú
    const char* sqlNeg = "INSERT INTO negocios (id, nombre, lat, lon) VALUES (?, ?, ?, ?);";
    const char* sqlItem = "INSERT INTO items_menu (id, negocio_id, nombre, precio) VALUES (?, ?, ?, ?);";

    for (const auto& n : s.negocios()) {
        if (sqlite3_prepare_v2(db_, sqlNeg, -1, &stmt, nullptr) != SQLITE_OK) {
            ejecutarSql("ROLLBACK;");
            if (errorMsg) *errorMsg = sqlite3_errmsg(db_);
            return false;
        }
        sqlite3_bind_int(stmt, 1, n.id());
        sqlite3_bind_text(stmt, 2, n.nombre().c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_double(stmt, 3, n.ubicacion().lat);
        sqlite3_bind_double(stmt, 4, n.ubicacion().lon);
        sqlite3_step(stmt);
        sqlite3_finalize(stmt);

        for (const auto& item : n.menu()) {
            if (sqlite3_prepare_v2(db_, sqlItem, -1, &stmt, nullptr) != SQLITE_OK) {
                ejecutarSql("ROLLBACK;");
                if (errorMsg) *errorMsg = sqlite3_errmsg(db_);
                return false;
            }
            sqlite3_bind_int(stmt, 1, item.id);
            sqlite3_bind_int(stmt, 2, n.id());
            sqlite3_bind_text(stmt, 3, item.nombre.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_double(stmt, 4, item.precio);
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);
        }
    }

    // 2. Clientes
    const char* sqlCli = "INSERT INTO clientes (id, nombre, lat, lon) VALUES (?, ?, ?, ?);";
    for (const auto& c : s.clientes()) {
        sqlite3_prepare_v2(db_, sqlCli, -1, &stmt, nullptr);
        sqlite3_bind_int(stmt, 1, c.id());
        sqlite3_bind_text(stmt, 2, c.nombre().c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_double(stmt, 3, c.ubicacion().lat);
        sqlite3_bind_double(stmt, 4, c.ubicacion().lon);
        sqlite3_step(stmt);
        sqlite3_finalize(stmt);
    }

    // 3. Mensajeros
    const char* sqlMen =
        "INSERT INTO mensajeros (id, nombre, lat, lon, vehiculo_tipo, placa, disponible) "
        "VALUES (?, ?, ?, ?, ?, ?, ?);";
    for (const auto& m : s.mensajeros()) {
        sqlite3_prepare_v2(db_, sqlMen, -1, &stmt, nullptr);
        sqlite3_bind_int(stmt, 1, m.id());
        sqlite3_bind_text(stmt, 2, m.nombre().c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_double(stmt, 3, m.ubicacion().lat);
        sqlite3_bind_double(stmt, 4, m.ubicacion().lon);
        sqlite3_bind_text(stmt, 5, m.vehiculo().tipo.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 6, m.vehiculo().placa.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 7, m.disponible() ? 1 : 0);
        sqlite3_step(stmt);
        sqlite3_finalize(stmt);
    }

    // 4. Órdenes y líneas de orden
    const char* sqlOrd =
        "INSERT INTO ordenes (id, cliente_id, negocio_id, mensajero_id, distancia_km, tarifa, estado) "
        "VALUES (?, ?, ?, ?, ?, ?, ?);";
    const char* sqlLin =
        "INSERT INTO lineas_orden (orden_id, item_id, nombre, cantidad, precio) "
        "VALUES (?, ?, ?, ?, ?);";

    for (const auto& o : s.ordenes()) {
        sqlite3_prepare_v2(db_, sqlOrd, -1, &stmt, nullptr);
        sqlite3_bind_int(stmt, 1, o.id());
        sqlite3_bind_int(stmt, 2, o.clienteId());
        sqlite3_bind_int(stmt, 3, o.negocioId());
        sqlite3_bind_int(stmt, 4, o.mensajeroId());
        sqlite3_bind_double(stmt, 5, o.distanciaKm());
        sqlite3_bind_double(stmt, 6, o.tarifa());
        sqlite3_bind_int(stmt, 7, static_cast<int>(o.estado()));
        sqlite3_step(stmt);
        sqlite3_finalize(stmt);

        for (const auto& l : o.lineas()) {
            sqlite3_prepare_v2(db_, sqlLin, -1, &stmt, nullptr);
            sqlite3_bind_int(stmt, 1, o.id());
            sqlite3_bind_int(stmt, 2, l.itemId);
            sqlite3_bind_text(stmt, 3, l.nombre.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_int(stmt, 4, l.cantidad);
            sqlite3_bind_double(stmt, 5, l.precio);
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);
        }
    }

    return ejecutarSql("COMMIT;", errorMsg);
}

bool DatabaseManager::cargarTodo(SistemaDelivery& s, string* errorMsg) {
    if (!db_ && !abrir()) {
        if (errorMsg) *errorMsg = "No se pudo abrir la base de datos SQLite3.";
        return false;
    }

    s.limpiarTodo();
    sqlite3_stmt* stmt = nullptr;

    // 1. Negocios
    if (sqlite3_prepare_v2(db_, "SELECT id, nombre, lat, lon FROM negocios ORDER BY id;",
                           -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            int id = sqlite3_column_int(stmt, 0);
            const unsigned char* txt = sqlite3_column_text(stmt, 1);
            string nombre = txt ? reinterpret_cast<const char*>(txt) : "";
            double lat = sqlite3_column_double(stmt, 2);
            double lon = sqlite3_column_double(stmt, 3);
            s.agregarNegocio(Negocio(id, nombre, {lat, lon}));
        }
        sqlite3_finalize(stmt);
    }

    // 2. Ítems de menú
    if (sqlite3_prepare_v2(db_, "SELECT id, negocio_id, nombre, precio FROM items_menu ORDER BY id;",
                           -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            int id = sqlite3_column_int(stmt, 0);
            int negId = sqlite3_column_int(stmt, 1);
            const unsigned char* txt = sqlite3_column_text(stmt, 2);
            string nombre = txt ? reinterpret_cast<const char*>(txt) : "";
            double precio = sqlite3_column_double(stmt, 3);
            Negocio* neg = s.buscarNegocio(negId);
            if (neg) {
                neg->agregarItemConId(id, nombre, precio);
            }
        }
        sqlite3_finalize(stmt);
    }

    // 3. Clientes
    if (sqlite3_prepare_v2(db_, "SELECT id, nombre, lat, lon FROM clientes ORDER BY id;",
                           -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            int id = sqlite3_column_int(stmt, 0);
            const unsigned char* txt = sqlite3_column_text(stmt, 1);
            string nombre = txt ? reinterpret_cast<const char*>(txt) : "";
            double lat = sqlite3_column_double(stmt, 2);
            double lon = sqlite3_column_double(stmt, 3);
            s.agregarCliente(Cliente(id, nombre, {lat, lon}));
        }
        sqlite3_finalize(stmt);
    }

    // 4. Mensajeros
    if (sqlite3_prepare_v2(
            db_,
            "SELECT id, nombre, lat, lon, vehiculo_tipo, placa, disponible FROM mensajeros ORDER BY id;",
            -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            int id = sqlite3_column_int(stmt, 0);
            const unsigned char* nTxt = sqlite3_column_text(stmt, 1);
            double lat = sqlite3_column_double(stmt, 2);
            double lon = sqlite3_column_double(stmt, 3);
            const unsigned char* vTxt = sqlite3_column_text(stmt, 4);
            const unsigned char* pTxt = sqlite3_column_text(stmt, 5);
            bool disp = sqlite3_column_int(stmt, 6) == 1;

            s.agregarMensajero(Mensajero(
                id,
                nTxt ? reinterpret_cast<const char*>(nTxt) : "",
                {lat, lon},
                {vTxt ? reinterpret_cast<const char*>(vTxt) : "",
                 pTxt ? reinterpret_cast<const char*>(pTxt) : ""},
                disp));
        }
        sqlite3_finalize(stmt);
    }

    // 5. Órdenes y líneas
    if (sqlite3_prepare_v2(
            db_,
            "SELECT id, cliente_id, negocio_id, mensajero_id, distancia_km, tarifa, estado FROM ordenes ORDER BY id;",
            -1, &stmt, nullptr) == SQLITE_OK) {
        vector<Orden> tempOrdenes;
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            int id = sqlite3_column_int(stmt, 0);
            int cliId = sqlite3_column_int(stmt, 1);
            int negId = sqlite3_column_int(stmt, 2);
            int menId = sqlite3_column_int(stmt, 3);
            double km = sqlite3_column_double(stmt, 4);
            double tarifa = sqlite3_column_double(stmt, 5);
            EstadoOrden est = static_cast<EstadoOrden>(sqlite3_column_int(stmt, 6));

            vector<LineaOrden> lineas;
            sqlite3_stmt* stmtLin = nullptr;
            if (sqlite3_prepare_v2(
                    db_,
                    "SELECT item_id, nombre, cantidad, precio FROM lineas_orden WHERE orden_id = ? ORDER BY id;",
                    -1, &stmtLin, nullptr) == SQLITE_OK) {
                sqlite3_bind_int(stmtLin, 1, id);
                while (sqlite3_step(stmtLin) == SQLITE_ROW) {
                    LineaOrden lo;
                    lo.itemId = sqlite3_column_int(stmtLin, 0);
                    const unsigned char* lTxt = sqlite3_column_text(stmtLin, 1);
                    lo.nombre = lTxt ? reinterpret_cast<const char*>(lTxt) : "";
                    lo.cantidad = sqlite3_column_int(stmtLin, 2);
                    lo.precio = sqlite3_column_double(stmtLin, 3);
                    lineas.push_back(lo);
                }
                sqlite3_finalize(stmtLin);
            }

            tempOrdenes.emplace_back(id, cliId, negId, menId, lineas, km, tarifa, est);
        }
        sqlite3_finalize(stmt);

        for (const auto& o : tempOrdenes) {
            s.agregarOrden(o);
        }
    }

    return true;
}
