#include "ModeloDelivery.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <numeric>

namespace {
constexpr double PI_VAL = 3.14159265358979323846;

string limpiarTexto(string s) {
    for (char& ch : s) {
        if (ch == '|' || ch == ';' || ch == ':') {
            ch = ' ';
        }
    }
    return s;
}

string formatearNumero(double v, int dec) {
    char buf[64];
    snprintf(buf, sizeof(buf), "%.*f", dec, v);
    return string(buf);
}
} // namespace

double Ubicacion::distanciaKm(const Ubicacion& o) const {
    const double R = 6371.0;
    const double rad = PI_VAL / 180.0;
    double dLat = (o.lat - lat) * rad;
    double dLon = (o.lon - lon) * rad;
    double a = sin(dLat / 2.0) * sin(dLat / 2.0) +
               cos(lat * rad) * cos(o.lat * rad) *
                   sin(dLon / 2.0) * sin(dLon / 2.0);
    return 2.0 * R * atan2(sqrt(a), sqrt(1.0 - a));
}

string estadoATexto(EstadoOrden e) {
    switch (e) {
    case EstadoOrden::Pendiente:  return "Pendiente";
    case EstadoOrden::Preparando: return "Preparando";
    case EstadoOrden::EnCamino:   return "En camino";
    case EstadoOrden::Entregado:  return "Entregado";
    }
    return "Desconocido";
}

Entidad::Entidad(int id, const string& nombre, Ubicacion ubi)
    : id_(id), nombre_(limpiarTexto(nombre)), ubi_(ubi) {}

string Entidad::baseSerializada() const {
    return to_string(id_) + "|" + nombre_ + "|" +
           formatearNumero(ubi_.lat, 6) + "|" + formatearNumero(ubi_.lon, 6);
}

Negocio::Negocio(int id, const string& nombre, Ubicacion u)
    : Entidad(id, nombre, u) {}

bool Negocio::agregarItem(const string& nombre, double precio) {
    int nuevoId = 1;
    for (const auto& item : menu_) {
        if (item.id >= nuevoId) {
            nuevoId = item.id + 1;
        }
    }
    return agregarItemConId(nuevoId, nombre, precio);
}

bool Negocio::agregarItemConId(int id, const string& nombre, double precio) {
    ItemMenu item;
    item.id = id;
    item.nombre = limpiarTexto(nombre);
    item.precio = precio;
    menu_.push_back(item);
    return true;
}

const ItemMenu* Negocio::buscarItem(int id) const {
    auto it = find_if(menu_.begin(), menu_.end(), [id](const ItemMenu& item) {
        return item.id == id;
    });
    return (it != menu_.end()) ? &(*it) : nullptr;
}

string Negocio::serializar() const {
    string out = "NEGOCIO|" + baseSerializada() + "\n";
    for (const auto& item : menu_) {
        out += "ITEM|" + to_string(id_) + "|" + to_string(item.id) + "|" +
               item.nombre + "|" + formatearNumero(item.precio, 2) + "\n";
    }
    return out;
}

Cliente::Cliente(int id, const string& nombre, Ubicacion u)
    : Entidad(id, nombre, u) {}

string Cliente::serializar() const {
    return "CLIENTE|" + baseSerializada() + "\n";
}

Mensajero::Mensajero(int id, const string& nombre, Ubicacion u, Vehiculo v, bool disp)
    : Entidad(id, nombre, u),
    vehiculo_{limpiarTexto(v.tipo), limpiarTexto(v.placa)},
    disponible_(disp) {}

string Mensajero::serializar() const {
    return "MENSAJERO|" + baseSerializada() + "|" + vehiculo_.tipo + "|" +
           vehiculo_.placa + "|" + (disponible_ ? "1" : "0") + "\n";
}

TarifaPorKm::TarifaPorKm(double base, double porKm, double minima)
    : base_(base), porKm_(porKm), minima_(minima) {}

double TarifaPorKm::calcular(double km) const {
    double t = base_ + porKm_ * km;
    return max(t, minima_);
}

Orden::Orden(int id, int cli, int neg, int men, const vector<LineaOrden>& lineas,
             double km, double tarifa, EstadoOrden est)
    : id_(id), clienteId_(cli), negocioId_(neg), mensajeroId_(men),
    lineas_(lineas), distanciaKm_(km), tarifa_(tarifa), estado_(est) {}

double Orden::subtotal() const {
    return accumulate(lineas_.begin(), lineas_.end(), 0.0,
                      [](double acc, const LineaOrden& l) {
                          return acc + (l.cantidad * l.precio);
                      });
}

bool Orden::avanzar() {
    if (estado_ == EstadoOrden::Entregado) {
        return false;
    }
    estado_ = static_cast<EstadoOrden>(static_cast<int>(estado_) + 1);
    return true;
}

string Orden::serializar() const {
    string s = "ORDEN|" + to_string(id_) + "|" + to_string(clienteId_) + "|" +
               to_string(negocioId_) + "|" + to_string(mensajeroId_) + "|" +
               formatearNumero(distanciaKm_, 4) + "|" + formatearNumero(tarifa_, 2) + "|" +
               to_string(static_cast<int>(estado_)) + "|";

    for (size_t i = 0; i < lineas_.size(); ++i) {
        if (i > 0) s += ";";
        s += to_string(lineas_[i].itemId) + ":" + to_string(lineas_[i].cantidad) + ":" +
             formatearNumero(lineas_[i].precio, 2) + ":" + lineas_[i].nombre;
    }
    return s + "\n";
}

Negocio* SistemaDelivery::registrarNegocio(const string& nombre, Ubicacion u) {
    negocios_.emplace_back(siguienteId(negocios_), nombre, u);
    return &negocios_.back();
}

Cliente* SistemaDelivery::registrarCliente(const string& nombre, Ubicacion u) {
    clientes_.emplace_back(siguienteId(clientes_), nombre, u);
    return &clientes_.back();
}

Mensajero* SistemaDelivery::registrarMensajero(const string& nombre, Ubicacion u, Vehiculo v) {
    mensajeros_.emplace_back(siguienteId(mensajeros_), nombre, u, v, true);
    return &mensajeros_.back();
}

void SistemaDelivery::limpiarTodo() {
    negocios_.clear();
    clientes_.clear();
    mensajeros_.clear();
    ordenes_.clear();
}

Mensajero* SistemaDelivery::mensajeroMasCercano(const Ubicacion& destino) {
    auto it = min_element(mensajeros_.begin(), mensajeros_.end(),
                          [&destino](const Mensajero& a, const Mensajero& b) {
                              if (!a.disponible()) return false;
                              if (!b.disponible()) return true;
                              return a.ubicacion().distanciaKm(destino) <
                                     b.ubicacion().distanciaKm(destino);
                          });

    if (it == mensajeros_.end() || !it->disponible()) {
        return nullptr;
    }
    return &(*it);
}

Orden* SistemaDelivery::crearOrden(int clienteId, int negocioId,
                                   const vector<LineaOrden>& carrito, string& error) {
    Cliente* c = buscarCliente(clienteId);
    Negocio* n = buscarNegocio(negocioId);

    if (!c) {
        error = "El cliente seleccionado no existe.";
        return nullptr;
    }
    if (!n) {
        error = "El negocio seleccionado no existe.";
        return nullptr;
    }
    if (carrito.empty()) {
        error = "El carrito esta vacio.";
        return nullptr;
    }

    Mensajero* m = mensajeroMasCercano(n->ubicacion());
    if (!m) {
        error = "No hay mensajeros disponibles en este momento.";
        return nullptr;
    }

    double km = n->ubicacion().distanciaKm(c->ubicacion());
    double tarifa = tarifa_.calcular(km);

    m->setDisponible(false);
    ordenes_.emplace_back(siguienteId(ordenes_), clienteId, negocioId, m->id(),
                          carrito, km, tarifa, EstadoOrden::Pendiente);
    return &ordenes_.back();
}

bool SistemaDelivery::avanzarOrden(int id, string& msg) {
    Orden* o = buscarOrden(id);
    if (!o) {
        msg = "La orden no existe.";
        return false;
    }
    if (!o->avanzar()) {
        msg = "La orden ya fue entregada.";
        return false;
    }
    if (o->estado() == EstadoOrden::Entregado) {
        Mensajero* m = buscarMensajero(o->mensajeroId());
        Cliente* c = buscarCliente(o->clienteId());
        if (m) {
            if (c) m->setUbicacion(c->ubicacion());
            m->setDisponible(true);
        }
    }
    msg = "Orden #" + to_string(id) + " ahora esta: " + estadoATexto(o->estado());
    return true;
}
