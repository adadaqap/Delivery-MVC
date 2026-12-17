#ifndef MAPAWIDGET_H
#define MAPAWIDGET_H

#include "ModeloDelivery.h"
#include <QPointF>
#include <QWidget>
#include <vector>

class MapaWidget : public QWidget {
    Q_OBJECT

    std::vector<Negocio> negocios_;
    std::vector<Cliente> clientes_;
    std::vector<Mensajero> mensajeros_;

    int negocioSeleccionadoId_ = -1;
    int clienteSeleccionadoId_ = -1;
    int mensajeroDestacadoId_ = -1;

    // Límites geográficos visibles (por defecto zona urbana de Puno)
    double minLat_ = -15.8600;
    double maxLat_ = -15.8200;
    double minLon_ = -70.0500;
    double maxLon_ = -70.0000;

    QPointF gpsAPunto(const Ubicacion& u) const;
    Ubicacion puntoAGps(const QPointF& pt) const;
    void ajustarLimitesAutomaticos();

signals:
    void ubicacionClickeada(double lat, double lon);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;

public:
    explicit MapaWidget(QWidget* parent = nullptr);

    void actualizarDatos(const std::vector<Negocio>& negocios,
                         const std::vector<Cliente>& clientes,
                         const std::vector<Mensajero>& mensajeros);
    void setRutaActiva(int negocioId, int clienteId, int mensajeroId = -1);
};

#endif // MAPAWIDGET_H
