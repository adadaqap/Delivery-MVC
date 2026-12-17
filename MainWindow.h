#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "DeliveryController.h"
#include "MapaWidget.h"
#include "ModeloDelivery.h"

#include <QComboBox>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <vector>

class MainWindow : public QMainWindow {
    Q_OBJECT

    DeliveryController controller_;
    std::vector<LineaOrden> carritoActual_;

    // Pestaña 1: Entidades y GPS
    QLineEdit* editNegNombre_;
    QDoubleSpinBox* spinNegLat_;
    QDoubleSpinBox* spinNegLon_;
    QComboBox* comboNegMenu_;
    QLineEdit* editItemNombre_;
    QDoubleSpinBox* spinItemPrecio_;

    QLineEdit* editCliNombre_;
    QDoubleSpinBox* spinCliLat_;
    QDoubleSpinBox* spinCliLon_;

    QLineEdit* editMenNombre_;
    QLineEdit* editMenVehiculo_;
    QLineEdit* editMenPlaca_;
    QDoubleSpinBox* spinMenLat_;
    QDoubleSpinBox* spinMenLon_;

    QComboBox* comboDistNeg_;
    QComboBox* comboDistCli_;
    QLabel* lblDistanciaTarifa_;
    MapaWidget* mapaWidget_;

    QTableWidget* tablaNegocios_;
    QTableWidget* tablaClientes_;
    QTableWidget* tablaMensajeros_;

    // Pestaña 2: Menú, Carrito y Órdenes
    QComboBox* comboOrdenCli_;
    QComboBox* comboOrdenNeg_;
    QComboBox* comboMenuItems_;
    QSpinBox* spinCantidad_;
    QTableWidget* tablaMenuNegocio_;
    QTableWidget* tablaCarrito_;
    QLabel* lblSubtotalCarrito_;

    QComboBox* comboFiltroEstado_;
    QTableWidget* tablaOrdenes_;
    QSpinBox* spinOrdenAvanzarId_;

    // Pestaña 3: SQLite3 y Serialización
    QPlainTextEdit* txtSerializado_;
    QLabel* lblEstadoPersistencia_;

private slots:
    void onRegistrarNegocio();
    void onAgregarItemMenu();
    void onRegistrarCliente();
    void onRegistrarMensajero();
    void onCalcularDistancia();
    void onMapaClickeado(double lat, double lon);

    void onCambioNegocioOrden(int index);
    void onAgregarAlCarrito();
    void onLimpiarCarrito();
    void onCrearOrden();
    void onAvanzarOrden();
    void onCambiarFiltroEstado(int index);

    void onGuardarSqlite();
    void onCargarSqlite();
    void onGuardarArchivo();
    void onCargarArchivo();
    void onRefrescarSerializado();

private:
    void construirInterfaz();
    QWidget* crearTabEntidades();
    QWidget* crearTabOrdenes();
    QWidget* crearTabPersistencia();

    void refrescarCombos();
    void refrescarTablasEntidades();
    void refrescarTablaMenuNegocio();
    void refrescarTablaCarrito();
    void refrescarTablaOrdenes();
    void refrescarMapa();
    void refrescarTodo();

public:
    explicit MainWindow(const QString& usuario, QWidget* parent = nullptr);
    ~MainWindow() override;
};

#endif // MAINWINDOW_H
