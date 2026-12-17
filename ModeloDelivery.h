#ifndef MODELODELIVERY_H
#define MODELODELIVERY_H

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

struct Ubicacion {
    double lat = 0.0;
    double lon = 0.0;

    double distanciaKm(const Ubicacion& o) const;
};

struct ItemMenu {
    int id = 0;
    string nombre;
    double precio = 0.0;
};

struct Vehiculo {
    string tipo;
    string placa;
};

struct LineaOrden {
    int itemId = 0;
    string nombre;
    int cantidad = 0;
    double precio = 0.0;
};

enum class EstadoOrden {
    Pendiente = 0,
    Preparando = 1,
    EnCamino = 2,
    Entregado = 3
};

string estadoATexto(EstadoOrden e);

class Entidad {
protected:
    int id_ = 0;
    string nombre_;
    Ubicacion ubi_;

    string baseSerializada() const;

public:
    Entidad() = default;
    Entidad(int id, const string& nombre, Ubicacion ubi);
    virtual ~Entidad() = default;

    int id() const { return id_; }
    const string& nombre() const { return nombre_; }
    const Ubicacion& ubicacion() const { return ubi_; }

    virtual string tipo() const = 0;
    virtual string serializar() const = 0;
};

class Negocio : public Entidad {
    vector<ItemMenu> menu_;

public:
    Negocio() = default;
    Negocio(int id, const string& nombre, Ubicacion u);

    string tipo() const override { return "NEGOCIO"; }
    bool agregarItem(const string& nombre, double precio);
    bool agregarItemConId(int id, const string& nombre, double precio);
    const ItemMenu* buscarItem(int id) const;
    const vector<ItemMenu>& menu() const { return menu_; }

    string serializar() const override;
};

class Cliente : public Entidad {
public:
    Cliente() = default;
    Cliente(int id, const string& nombre, Ubicacion u);

    string tipo() const override { return "CLIENTE"; }
    string serializar() const override;
};

class Mensajero : public Entidad {
    Vehiculo vehiculo_;
    bool disponible_ = true;

public:
    Mensajero() = default;
    Mensajero(int id, const string& nombre, Ubicacion u, Vehiculo v, bool disp = true);

    string tipo() const override { return "MENSAJERO"; }
    bool disponible() const { return disponible_; }
    void setDisponible(bool d) { disponible_ = d; }
    void setUbicacion(const Ubicacion& u) { ubi_ = u; }
    const Vehiculo& vehiculo() const { return vehiculo_; }

    string serializar() const override;
};

class CalculadoraTarifa {
public:
    virtual ~CalculadoraTarifa() = default;
    virtual double calcular(double km) const = 0;
};

class TarifaPorKm : public CalculadoraTarifa {
    double base_;
    double porKm_;
    double minima_;

public:
    TarifaPorKm(double base = 3.0, double porKm = 1.5, double minima = 4.0);
    double calcular(double km) const override;
};

class Orden {
    int id_ = 0;
    int clienteId_ = 0;
    int negocioId_ = 0;
    int mensajeroId_ = 0;
    vector<LineaOrden> lineas_;
    double distanciaKm_ = 0.0;
    double tarifa_ = 0.0;
    EstadoOrden estado_ = EstadoOrden::Pendiente;

public:
    Orden() = default;
    Orden(int id, int cli, int neg, int men, const vector<LineaOrden>& lineas,
          double km, double tarifa, EstadoOrden est = EstadoOrden::Pendiente);

    int id() const { return id_; }
    int clienteId() const { return clienteId_; }
    int negocioId() const { return negocioId_; }
    int mensajeroId() const { return mensajeroId_; }
    const vector<LineaOrden>& lineas() const { return lineas_; }
    double distanciaKm() const { return distanciaKm_; }
    double tarifa() const { return tarifa_; }
    EstadoOrden estado() const { return estado_; }

    double subtotal() const;
    double total() const { return subtotal() + tarifa_; }
    bool avanzar();
    string serializar() const;
};

class SistemaDelivery {
    vector<Negocio> negocios_;
    vector<Cliente> clientes_;
    vector<Mensajero> mensajeros_;
    vector<Orden> ordenes_;
    TarifaPorKm tarifa_;

    template <typename T>
    static int siguienteId(const vector<T>& vec) {
        int maxId = 0;
        for (const auto& elem : vec) {
            if (elem.id() > maxId) maxId = elem.id();
        }
        return maxId + 1;
    }

    template <typename T>
    static T* buscarPorId(vector<T>& vec, int id) {
        auto it = std::find_if(vec.begin(), vec.end(), [id](const T& elem) {
            return elem.id() == id;
        });
        return (it != vec.end()) ? &(*it) : nullptr;
    }

public:
    Negocio* registrarNegocio(const string& nombre, Ubicacion u);
    Cliente* registrarCliente(const string& nombre, Ubicacion u);
    Mensajero* registrarMensajero(const string& nombre, Ubicacion u, Vehiculo v);

    void agregarNegocio(const Negocio& n) { negocios_.push_back(n); }
    void agregarCliente(const Cliente& c) { clientes_.push_back(c); }
    void agregarMensajero(const Mensajero& m) { mensajeros_.push_back(m); }
    void agregarOrden(const Orden& o) { ordenes_.push_back(o); }
    void limpiarTodo();

    const vector<Negocio>& negocios() const { return negocios_; }
    const vector<Cliente>& clientes() const { return clientes_; }
    const vector<Mensajero>& mensajeros() const { return mensajeros_; }
    const vector<Orden>& ordenes() const { return ordenes_; }

    Negocio* buscarNegocio(int id) { return buscarPorId(negocios_, id); }
    Cliente* buscarCliente(int id) { return buscarPorId(clientes_, id); }
    Mensajero* buscarMensajero(int id) { return buscarPorId(mensajeros_, id); }
    Orden* buscarOrden(int id) { return buscarPorId(ordenes_, id); }

    Mensajero* mensajeroMasCercano(const Ubicacion& destino);
    Orden* crearOrden(int clienteId, int negocioId, const vector<LineaOrden>& carrito, string& error);
    bool avanzarOrden(int id, string& msg);
};

#endif // MODELODELIVERY_H
