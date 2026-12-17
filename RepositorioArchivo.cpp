#include "RepositorioArchivo.h"

#include <fstream>
#include <sstream>
#include <vector>

namespace {
vector<string> dividirCadena(const string& s, char delim) {
    vector<string> partes;
    string actual;
    stringstream ss(s);
    while (getline(ss, actual, delim)) {
        partes.push_back(actual);
    }
    if (!s.empty() && s.back() == delim) {
        partes.push_back("");
    }
    return partes;
}
} // namespace

RepositorioArchivo::RepositorioArchivo(string e, string o)
    : archEntidades_(move(e)), archOrdenes_(move(o)) {}

string RepositorioArchivo::exportarTextoSerializado(const SistemaDelivery& s) const {
    string out;
    for (const auto& n : s.negocios()) out += n.serializar();
    for (const auto& c : s.clientes()) out += c.serializar();
    for (const auto& m : s.mensajeros()) out += m.serializar();
    for (const auto& ord : s.ordenes()) out += ord.serializar();
    return out;
}

bool RepositorioArchivo::guardar(const SistemaDelivery& s) const {
    ofstream fe(archEntidades_);
    ofstream fo(archOrdenes_);
    if (!fe.is_open() || !fo.is_open()) {
        return false;
    }

    for (const auto& n : s.negocios()) fe << n.serializar();
    for (const auto& c : s.clientes()) fe << c.serializar();
    for (const auto& m : s.mensajeros()) fe << m.serializar();
    for (const auto& ord : s.ordenes()) fo << ord.serializar();

    return true;
}

bool RepositorioArchivo::leer(SistemaDelivery& s) const {
    ifstream fe(archEntidades_);
    ifstream fo(archOrdenes_);
    if (!fe.is_open() && !fo.is_open()) {
        return false;
    }

    s.limpiarTodo();
    string linea;

    while (getline(fe, linea)) {
        if (linea.empty()) continue;
        vector<string> p = dividirCadena(linea, '|');
        try {
            if (p[0] == "NEGOCIO" && p.size() >= 5) {
                s.agregarNegocio(Negocio(stoi(p[1]), p[2], {stod(p[3]), stod(p[4])}));
            } else if (p[0] == "ITEM" && p.size() >= 5) {
                Negocio* neg = s.buscarNegocio(stoi(p[1]));
                if (neg) neg->agregarItemConId(stoi(p[2]), p[3], stod(p[4]));
            } else if (p[0] == "CLIENTE" && p.size() >= 5) {
                s.agregarCliente(Cliente(stoi(p[1]), p[2], {stod(p[3]), stod(p[4])}));
            } else if (p[0] == "MENSAJERO" && p.size() >= 8) {
                s.agregarMensajero(Mensajero(stoi(p[1]), p[2], {stod(p[3]), stod(p[4])},
                                             {p[5], p[6]}, p[7] == "1"));
            }
        } catch (...) {
            // Ignora líneas corruptas
        }
    }

    while (getline(fo, linea)) {
        if (linea.empty()) continue;
        vector<string> p = dividirCadena(linea, '|');
        if (p.size() < 9 || p[0] != "ORDEN") continue;
        try {
            vector<LineaOrden> lineas;
            vector<string> toks = dividirCadena(p[8], ';');
            for (const auto& tok : toks) {
                if (tok.empty()) continue;
                vector<string> q = dividirCadena(tok, ':');
                if (q.size() < 4) continue;
                LineaOrden lo;
                lo.itemId = stoi(q[0]);
                lo.cantidad = stoi(q[1]);
                lo.precio = stod(q[2]);
                lo.nombre = q[3];
                lineas.push_back(lo);
            }
            s.agregarOrden(Orden(stoi(p[1]), stoi(p[2]), stoi(p[3]), stoi(p[4]),
                                 lineas, stod(p[5]), stod(p[6]),
                                 static_cast<EstadoOrden>(stoi(p[7]))));
        } catch (...) {
            // Ignora órdenes corruptas
        }
    }

    return true;
}
