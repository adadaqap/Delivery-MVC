#ifndef DELIVERYCONTROLLER_H
#define DELIVERYCONTROLLER_H

#include "DatabaseManager.h"
#include "ModeloDelivery.h"
#include "RepositorioArchivo.h"
#include <string>
#include <vector>

using namespace std;

class DeliveryController {
    SistemaDelivery sistema_;
    DatabaseManager db_;
    RepositorioArchivo repoArchivo_;
    string usuarioActual_;
    string rolActual_;

public:
    DeliveryController();

    bool iniciarSesion(const string& usuario, const string& clave, string& mensaje);
    string usuarioActual() const { return usuarioActual_; }
    string rolActual() const { return rolActual_; }

    const SistemaDelivery& sistema() const { return sistema_; }
    SistemaDelivery& sistemaMutable() { return sistema_; }

    bool registrarNegocio(const string& nombre, double lat, double lon, string& msg);
    bool agregarItemMenu(int negocioId, const string& nombreItem, double precio, string& msg);
    bool registrarCliente(const string& nombre, double lat, double lon, string& msg);
    bool registrarMensajero(const string& nombre, double lat, double lon,
                            const string& tipoVehiculo, const string& placa, string& msg);

    bool calcularDistanciaYTarifa(int negocioId, int clienteId, double& kmOut,
                                  double& tarifaOut, string& error) const;

    bool crearOrden(int clienteId, int negocioId, const vector<LineaOrden>& carrito,
                    int& mensajeroAsignadoId, string& mensajeroNombreOut,
                    double& totalOut, string& msg);

    bool avanzarEstadoOrden(int ordenId, string& msg);
    vector<Orden> filtrarOrdenesPorEstado(int filtroEstado /* -1 = todos */) const;

    bool guardarEnSqlite(string& msg);
    bool cargarDesdeSqlite(string& msg);

    bool guardarEnArchivo(string& msg) const;
    bool cargarDesdeArchivo(string& msg);
    string obtenerVistaSerializada() const;
    void cargarDatosEjemploPuno();
};

#endif // DELIVERYCONTROLLER_H
