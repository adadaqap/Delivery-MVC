#include "MapaWidget.h"

#include <QFont>
#include <QMouseEvent>
#include <QPainter>
#include <QPen>
#include <algorithm>
#include <cmath>

MapaWidget::MapaWidget(QWidget* parent) : QWidget(parent) {
    setMinimumHeight(260);
    setCursor(Qt::CrossCursor);
}

void MapaWidget::ajustarLimitesAutomaticos() {
    double loLat = minLat_, hiLat = maxLat_;
    double loLon = minLon_, hiLon = maxLon_;
    bool tienePuntos = false;

    auto incluir = [&](const Ubicacion& u) {
        if (!tienePuntos) {
            loLat = hiLat = u.lat;
            loLon = hiLon = u.lon;
            tienePuntos = true;
        } else {
            loLat = std::min(loLat, u.lat);
            hiLat = std::max(hiLat, u.lat);
            loLon = std::min(loLon, u.lon);
            hiLon = std::max(hiLon, u.lon);
        }
    };

    for (const auto& n : negocios_) incluir(n.ubicacion());
    for (const auto& c : clientes_) incluir(c.ubicacion());
    for (const auto& m : mensajeros_) incluir(m.ubicacion());

    if (!tienePuntos) {
        minLat_ = -15.8600;
        maxLat_ = -15.8200;
        minLon_ = -70.0500;
        maxLon_ = -70.0000;
        return;
    }

    double padLat = std::max(0.008, (hiLat - loLat) * 0.25);
    double padLon = std::max(0.010, (hiLon - loLon) * 0.25);
    minLat_ = loLat - padLat;
    maxLat_ = hiLat + padLat;
    minLon_ = loLon - padLon;
    maxLon_ = hiLon + padLon;
}

QPointF MapaWidget::gpsAPunto(const Ubicacion& u) const {
    const int margen = 28;
    double w = std::max(1.0, static_cast<double>(width() - 2 * margen));
    double h = std::max(1.0, static_cast<double>(height() - 2 * margen));

    double normX = (u.lon - minLon_) / std::max(1e-9, (maxLon_ - minLon_));
    double normY = (maxLat_ - u.lat) / std::max(1e-9, (maxLat_ - minLat_));

    double x = margen + normX * w;
    double y = margen + normY * h;
    return QPointF(x, y);
}

Ubicacion MapaWidget::puntoAGps(const QPointF& pt) const {
    const int margen = 28;
    double w = std::max(1.0, static_cast<double>(width() - 2 * margen));
    double h = std::max(1.0, static_cast<double>(height() - 2 * margen));

    double normX = (pt.x() - margen) / w;
    double normY = (pt.y() - margen) / h;

    Ubicacion u;
    u.lon = minLon_ + normX * (maxLon_ - minLon_);
    u.lat = maxLat_ - normY * (maxLat_ - minLat_);
    return u;
}

void MapaWidget::actualizarDatos(const std::vector<Negocio>& negocios,
                                 const std::vector<Cliente>& clientes,
                                 const std::vector<Mensajero>& mensajeros) {
    negocios_ = negocios;
    clientes_ = clientes;
    mensajeros_ = mensajeros;
    ajustarLimitesAutomaticos();
    update();
}

void MapaWidget::setRutaActiva(int negocioId, int clienteId, int mensajeroId) {
    negocioSeleccionadoId_ = negocioId;
    clienteSeleccionadoId_ = clienteId;
    mensajeroDestacadoId_ = mensajeroId;
    update();
}

void MapaWidget::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        Ubicacion u = puntoAGps(event->position());
        emit ubicacionClickeada(u.lat, u.lon);
    }
    QWidget::mousePressEvent(event);
}

void MapaWidget::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    // Fondo estilo mapa urbano suave
    p.fillRect(rect(), QColor("#EBF1F5"));

    // Cuadrícula de referencia GPS
    p.setPen(QPen(QColor("#D5E0E8"), 1, Qt::DotLine));
    const int divisiones = 6;
    for (int i = 1; i < divisiones; ++i) {
        double x = width() * (static_cast<double>(i) / divisiones);
        double y = height() * (static_cast<double>(i) / divisiones);
        p.drawLine(QPointF(x, 0), QPointF(x, height()));
        p.drawLine(QPointF(0, y), QPointF(width(), y));
    }

    // Borde del mapa
    p.setPen(QPen(QColor("#CBD5E1"), 1.5));
    p.drawRoundedRect(rect().adjusted(1, 1, -1, -1), 10, 10);

    // Localizar entidades seleccionadas para trazar ruta
    const Negocio* negSel = nullptr;
    for (const auto& n : negocios_) {
        if (n.id() == negocioSeleccionadoId_) {
            negSel = &n;
            break;
        }
    }
    const Cliente* cliSel = nullptr;
    for (const auto& c : clientes_) {
        if (c.id() == clienteSeleccionadoId_) {
            cliSel = &c;
            break;
        }
    }
    const Mensajero* menSel = nullptr;
    for (const auto& m : mensajeros_) {
        if (m.id() == mensajeroDestacadoId_) {
            menSel = &m;
            break;
        }
    }

    if (negSel && cliSel) {
        QPointF pNeg = gpsAPunto(negSel->ubicacion());
        QPointF pCli = gpsAPunto(cliSel->ubicacion());

        p.setPen(QPen(QColor("#FF5A36"), 2.5, Qt::DashLine));
        p.drawLine(pNeg, pCli);

        double km = negSel->ubicacion().distanciaKm(cliSel->ubicacion());
        QPointF mid((pNeg.x() + pCli.x()) / 2.0, (pNeg.y() + pCli.y()) / 2.0);
        p.setPen(QPen(QColor("#1E293B"), 1));
        p.setBrush(QColor("#FFFFFF"));
        QRectF badgeRect(mid.x() - 42, mid.y() - 12, 84, 22);
        p.drawRoundedRect(badgeRect, 5, 5);
        p.setFont(QFont("Segoe UI", 8, QFont::Bold));
        p.drawText(badgeRect, Qt::AlignCenter, QString("%1 km").arg(km, 0, 'f', 2));

        if (menSel) {
            QPointF pMen = gpsAPunto(menSel->ubicacion());
            p.setPen(QPen(QColor("#0284C7"), 2, Qt::DotLine));
            p.drawLine(pMen, pNeg);
        }
    }

    p.setFont(QFont("Segoe UI", 8, QFont::Bold));

    // Dibujar Negocios (naranja)
    for (const auto& n : negocios_) {
        QPointF pt = gpsAPunto(n.ubicacion());
        p.setBrush(QColor("#FF5A36"));
        p.setPen(QPen(Qt::white, 2));
        p.drawEllipse(pt, 8, 8);

        p.setPen(QColor("#9A3412"));
        p.drawText(pt.x() + 11, pt.y() + 4, QString::fromStdString(n.nombre()));
    }

    // Dibujar Clientes (azul)
    for (const auto& c : clientes_) {
        QPointF pt = gpsAPunto(c.ubicacion());
        p.setBrush(QColor("#2563EB"));
        p.setPen(QPen(Qt::white, 2));
        QRectF sq(pt.x() - 7, pt.y() - 7, 14, 14);
        p.drawRoundedRect(sq, 3, 3);

        p.setPen(QColor("#1E3A8A"));
        p.drawText(pt.x() + 11, pt.y() + 4, QString::fromStdString(c.nombre()));
    }

    // Dibujar Mensajeros (verde disponible / rojo ocupado)
    for (const auto& m : mensajeros_) {
        QPointF pt = gpsAPunto(m.ubicacion());
        p.setBrush(m.disponible() ? QColor("#059669") : QColor("#DC2626"));
        p.setPen(QPen(Qt::white, 2));
        QPolygonF tri;
        tri << QPointF(pt.x(), pt.y() - 9)
            << QPointF(pt.x() - 8, pt.y() + 7)
            << QPointF(pt.x() + 8, pt.y() + 7);
        p.drawPolygon(tri);

        p.setPen(m.disponible() ? QColor("#065F46") : QColor("#991B1B"));
        p.drawText(pt.x() + 11, pt.y() + 4, QString::fromStdString(m.nombre()));
    }

    // Leyenda inferior izquierda
    p.setFont(QFont("Segoe UI", 8));
    p.setPen(QColor("#475569"));
    p.drawText(12, height() - 10,
               "Circulo: Negocio | Cuadro: Cliente | Triangulo: Mensajero (Verde=Libre, Rojo=Ocupado) | Clic: capturar GPS");
}
