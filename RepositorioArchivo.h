#ifndef REPOSITORIOARCHIVO_H
#define REPOSITORIOARCHIVO_H

#include "ModeloDelivery.h"
#include <string>

using namespace std;

class RepositorioArchivo {
    string archEntidades_;
    string archOrdenes_;

public:
    explicit RepositorioArchivo(string e = "entidades.txt", string o = "ordenes.txt");

    string exportarTextoSerializado(const SistemaDelivery& s) const;
    bool guardar(const SistemaDelivery& s) const;
    bool leer(SistemaDelivery& s) const;
};

#endif // REPOSITORIOARCHIVO_H
