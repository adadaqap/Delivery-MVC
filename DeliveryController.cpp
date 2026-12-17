#include "DeliveryController.h"

#include <algorithm>
#include <iterator>

DeliveryController::DeliveryController()
    : db_("delivery.db"),
    repoArchivo_("entidades.txt", "ordenes.txt"),
    usuarioActual_("invitado"),
    rolActual_("Operador") {
    string dummy;
    if (!db_.cargarTodo(sistema_, &dummy)) {
        repoArchivo_.leer(sistema_);
    }
    if (sistema_.negocios().empty() && sistema_.clientes().empty() &&
        sistema_.mensajeros().empty()) {
        cargarDatosEjemploPuno();
    }
}

bool DeliveryController::iniciarSesion(const string& usuario, const string& clave, string& mensaje) {
    if (usuario.empty() || clave.empty()) {
        mensaje = "Ingresa usuario y contrasena.";
        return false;
    }
    if ((usuario == "admin" && clave == "1234") ||
        (usuario == "operador" && clave == "puno2026")) {
        usuarioActual_ = usuario;
        rolActual_ = (usuario == "admin") ? "Administrador" : "Operador Delivery";
        mensaje = "Bienvenido, " + usuarioActual_ + " (" + rolActual_ + ").";
        return true;
    }
    mensaje = "Credenciales invalidas. Prueba con admin / 1234 u operador / puno2026.";
    return false;
}

bool DeliveryController::registrarNegocio(const string& nombre, double lat, double lon, string& msg) {
    if (nombre.empty()) {
        msg = "El nombre del negocio no puede estar vacio.";
        return false;
    }
    Negocio* n = sistema_.registrarNegocio(nombre, {lat, lon});
    if (!n) {
        msg = "No se pudo registrar el negocio.";
        return false;
    }
    msg = "Negocio #" + to_string(n->id()) + " registrado.";
    return true;
}

bool DeliveryController::agregarItemMenu(int negocioId, const string& nombreItem,
                                         double precio, string& msg) {
    Negocio* n = sistema_.buscarNegocio(negocioId);
    if (!n) {
        msg = "Negocio no encontrado.";
        return false;
    }
    if (nombreItem.empty() || precio <= 0.0) {
        msg = "Ingresa un nombre valido y un precio mayor a 0.";
        return false;
    }
    n->agregarItem(nombreItem, precio);
    msg = "Item agregado al menu de " + n->nombre() + ".";
    return true;
}

bool DeliveryController::registrarCliente(const string& nombre, double lat, double lon, string& msg) {
    if (nombre.empty()) {
        msg = "El nombre del cliente no puede estar vacio.";
        return false;
    }
    Cliente* c = sistema_.registrarCliente(nombre, {lat, lon});
    if (!c) {
        msg = "No se pudo registrar el cliente.";
        return false;
    }
    msg = "Cliente #" + to_string(c->id()) + " registrado.";
    return true;
}

bool DeliveryController::registrarMensajero(const string& nombre, double lat, double lon,
                                            const string& tipoVehiculo, const string& placa,
                                            string& msg) {
    if (nombre.empty() || tipoVehiculo.empty() || placa.empty()) {
        msg = "Completa nombre, tipo de vehiculo y placa.";
        return false;
    }
    Mensajero* m = sistema_.registrarMensajero(nombre, {lat, lon}, {tipoVehiculo, placa});
    if (!m) {
        msg = "No se pudo registrar el mensajero.";
        return false;
    }
    msg = "Mensajero #" + to_string(m->id()) + " registrado.";
    return true;
}

bool DeliveryController::calcularDistanciaYTarifa(int negocioId, int clienteId, double& kmOut,
                                                  double& tarifaOut, string& error) const {
    SistemaDelivery& ref = const_cast<SistemaDelivery&>(sistema_);
    Negocio* n = ref.buscarNegocio(negocioId);
    Cliente* c = ref.buscarCliente(clienteId);
    if (!n || !c) {
        error = "Selecciona un negocio y un cliente validos.";
        return false;
    }
    TarifaPorKm calc;
    kmOut = n->ubicacion().distanciaKm(c->ubicacion());
    tarifaOut = calc.calcular(kmOut);
    return true;
}

bool DeliveryController::crearOrden(int clienteId, int negocioId, const vector<LineaOrden>& carrito,
                                    int& mensajeroAsignadoId, string& mensajeroNombreOut,
                                    double& totalOut, string& msg) {
    string err;
    Orden* ord = sistema_.crearOrden(clienteId, negocioId, carrito, err);
    if (!ord) {
        msg = err;
        return false;
    }
    Mensajero* m = sistema_.buscarMensajero(ord->mensajeroId());
    mensajeroAsignadoId = ord->mensajeroId();
    mensajeroNombreOut = m ? m->nombre() : "Desconocido";
    totalOut = ord->total();
    msg = "Orden #" + to_string(ord->id()) + " creada. Mensajero asignado: " + mensajeroNombreOut;
    return true;
}

bool DeliveryController::avanzarEstadoOrden(int ordenId, string& msg) {
    return sistema_.avanzarOrden(ordenId, msg);
}

vector<Orden> DeliveryController::filtrarOrdenesPorEstado(int filtroEstado) const {
    const auto& todas = sistema_.ordenes();
    if (filtroEstado < 0) {
        return todas;
    }
    vector<Orden> filtradas;
    copy_if(todas.begin(), todas.end(), back_inserter(filtradas),
            [filtroEstado](const Orden& o) {
                return static_cast<int>(o.estado()) == filtroEstado;
            });
    return filtradas;
}

bool DeliveryController::guardarEnSqlite(string& msg) {
    string err;
    if (!db_.guardarTodo(sistema_, &err)) {
        msg = "Error al guardar en SQLite3: " + err;
        return false;
    }
    msg = "Datos guardados correctamente en SQLite3 (delivery.db).";
    return true;
}

bool DeliveryController::cargarDesdeSqlite(string& msg) {
    string err;
    if (!db_.cargarTodo(sistema_, &err)) {
        msg = "Error al cargar desde SQLite3: " + err;
        return false;
    }
    msg = "Datos cargados desde SQLite3 (delivery.db).";
    return true;
}

bool DeliveryController::guardarEnArchivo(string& msg) const {
    if (!repoArchivo_.guardar(sistema_)) {
        msg = "No se pudieron escribir los archivos serializados.";
        return false;
    }
    msg = "Datos serializados en entidades.txt y ordenes.txt.";
    return true;
}

bool DeliveryController::cargarDesdeArchivo(string& msg) {
    if (!repoArchivo_.leer(sistema_)) {
        msg = "No se encontraron archivos serializados para leer.";
        return false;
    }
    msg = "Datos deserializados desde entidades.txt y ordenes.txt.";
    return true;
}

string DeliveryController::obtenerVistaSerializada() const {
    return repoArchivo_.exportarTextoSerializado(sistema_);
}

void DeliveryController::cargarDatosEjemploPuno() {
    Negocio* n1 = sistema_.registrarNegocio("Picanteria Altiplano", {-15.8402, -70.0219});
    if (n1) {
        n1->agregarItem("Chairo Puneno", 12.00);
        n1->agregarItem("Trucha Frita", 22.00);
    }
    Negocio* n2 = sistema_.registrarNegocio("Cafe & Pan Plaza", {-15.8425, -70.0250});
    if (n2) {
        n2->agregarItem("Cafe de Sandia", 9.50);
        n2->agregarItem("Empanada de Queso", 5.00);
    }

    sistema_.registrarCliente("Carlos Mamani", {-15.8360, -70.0190});
    sistema_.registrarCliente("Lucia Quispe", {-15.8480, -70.0310});

    sistema_.registrarMensajero("Pedro Condori", {-15.8410, -70.0230}, {"moto", "1234-AB"});
    sistema_.registrarMensajero("Sofia Apaza", {-15.8385, -70.0205}, {"bicicleta", "BICI-02"});
}
