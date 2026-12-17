#include "MainWindow.h"

#include <QAbstractItemView>
#include <QBrush>
#include <QColor>
#include <QFont>
#include <QFrame>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QTabWidget>
#include <QVBoxLayout>
#include <cmath>

namespace {
void configurarTablaBonita(QTableWidget* tabla) {
    tabla->setAlternatingRowColors(true);
    tabla->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabla->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabla->setSelectionMode(QAbstractItemView::SingleSelection);
    tabla->verticalHeader()->setVisible(false);
    tabla->horizontalHeader()->setStretchLastSection(true);
}
} // namespace

MainWindow::MainWindow(const QString& usuario, QWidget* parent)
    : QMainWindow(parent) {
    setWindowTitle(QString("Delivery Puno - MVC + STL + Qt + SQLite3 (%1)").arg(usuario));
    resize(1180, 780);
    construirInterfaz();
    refrescarTodo();
}

MainWindow::~MainWindow() {
    string msg;
    controller_.guardarEnSqlite(msg);
    controller_.guardarEnArchivo(msg);
}

void MainWindow::construirInterfaz() {
    auto* central = new QWidget(this);
    auto* mainLay = new QVBoxLayout(central);
    mainLay->setContentsMargins(12, 12, 12, 12);
    mainLay->setSpacing(10);

    auto* banner = new QFrame(central);
    banner->setObjectName("HeaderBanner");
    auto* bannerLay = new QVBoxLayout(banner);
    bannerLay->setContentsMargins(14, 10, 14, 10);
    bannerLay->setSpacing(2);

    auto* lblTit = new QLabel("Delivery Puno — Panel de Operaciones", banner);
    lblTit->setObjectName("HeaderTitle");
    auto* lblSub = new QLabel(
        "Arquitectura MVC | Contenedores y Algoritmos STL | Mapa GPS | SQLite3 & Serializacion",
        banner);
    lblSub->setObjectName("HeaderSubtitle");

    bannerLay->addWidget(lblTit);
    bannerLay->addWidget(lblSub);

    auto* tabs = new QTabWidget(central);
    tabs->addTab(crearTabEntidades(), "Entidades y Mapa GPS");
    tabs->addTab(crearTabOrdenes(), "Menu, Carrito y Ordenes");
    tabs->addTab(crearTabPersistencia(), "SQLite3 y Serializacion");

    mainLay->addWidget(banner);
    mainLay->addWidget(tabs);
    setCentralWidget(central);
}

QWidget* MainWindow::crearTabEntidades() {
    auto* tab = new QWidget(this);
    auto* root = new QVBoxLayout(tab);
    root->setSpacing(8);
    auto* topRow = new QHBoxLayout();
    topRow->setSpacing(10);

    // Registrar Negocio
    auto* grpNeg = new QGroupBox("Registrar Negocio", tab);
    auto* layNeg = new QVBoxLayout(grpNeg);
    editNegNombre_ = new QLineEdit(grpNeg);
    editNegNombre_->setPlaceholderText("Nombre del restaurante o tienda");
    spinNegLat_ = new QDoubleSpinBox(grpNeg);
    spinNegLat_->setRange(-90.0, 90.0);
    spinNegLat_->setDecimals(5);
    spinNegLat_->setValue(-15.8402);
    spinNegLon_ = new QDoubleSpinBox(grpNeg);
    spinNegLon_->setRange(-180.0, 180.0);
    spinNegLon_->setDecimals(5);
    spinNegLon_->setValue(-70.0219);
    auto* btnRegNeg = new QPushButton("Guardar Negocio", grpNeg);
    layNeg->addWidget(editNegNombre_);
    layNeg->addWidget(spinNegLat_);
    layNeg->addWidget(spinNegLon_);
    layNeg->addWidget(btnRegNeg);

    // Agregar Ítem al Menú
    auto* grpItem = new QGroupBox("Agregar Item a Menu", tab);
    auto* layItem = new QVBoxLayout(grpItem);
    comboNegMenu_ = new QComboBox(grpItem);
    editItemNombre_ = new QLineEdit(grpItem);
    editItemNombre_->setPlaceholderText("Nombre del plato o producto");
    spinItemPrecio_ = new QDoubleSpinBox(grpItem);
    spinItemPrecio_->setRange(0.50, 9999.0);
    spinItemPrecio_->setDecimals(2);
    spinItemPrecio_->setValue(10.00);
    auto* btnAddItem = new QPushButton("Agregar al Menu", grpItem);
    layItem->addWidget(comboNegMenu_);
    layItem->addWidget(editItemNombre_);
    layItem->addWidget(spinItemPrecio_);
    layItem->addWidget(btnAddItem);

    // Registrar Cliente
    auto* grpCli = new QGroupBox("Registrar Cliente", tab);
    auto* layCli = new QVBoxLayout(grpCli);
    editCliNombre_ = new QLineEdit(grpCli);
    editCliNombre_->setPlaceholderText("Nombre del cliente");
    spinCliLat_ = new QDoubleSpinBox(grpCli);
    spinCliLat_->setRange(-90.0, 90.0);
    spinCliLat_->setDecimals(5);
    spinCliLat_->setValue(-15.8360);
    spinCliLon_ = new QDoubleSpinBox(grpCli);
    spinCliLon_->setRange(-180.0, 180.0);
    spinCliLon_->setDecimals(5);
    spinCliLon_->setValue(-70.0190);
    auto* btnRegCli = new QPushButton("Guardar Cliente", grpCli);
    layCli->addWidget(editCliNombre_);
    layCli->addWidget(spinCliLat_);
    layCli->addWidget(spinCliLon_);
    layCli->addWidget(btnRegCli);

    // Registrar Mensajero
    auto* grpMen = new QGroupBox("Registrar Mensajero", tab);
    auto* layMen = new QVBoxLayout(grpMen);
    editMenNombre_ = new QLineEdit(grpMen);
    editMenNombre_->setPlaceholderText("Nombre del chofer");
    editMenVehiculo_ = new QLineEdit(grpMen);
    editMenVehiculo_->setPlaceholderText("moto / bicicleta / auto");
    editMenPlaca_ = new QLineEdit(grpMen);
    editMenPlaca_->setPlaceholderText("Placa");
    spinMenLat_ = new QDoubleSpinBox(grpMen);
    spinMenLat_->setRange(-90.0, 90.0);
    spinMenLat_->setDecimals(5);
    spinMenLat_->setValue(-15.8410);
    spinMenLon_ = new QDoubleSpinBox(grpMen);
    spinMenLon_->setRange(-180.0, 180.0);
    spinMenLon_->setDecimals(5);
    spinMenLon_->setValue(-70.0230);
    auto* btnRegMen = new QPushButton("Guardar Mensajero", grpMen);
    layMen->addWidget(editMenNombre_);
    layMen->addWidget(editMenVehiculo_);
    layMen->addWidget(editMenPlaca_);
    layMen->addWidget(spinMenLat_);
    layMen->addWidget(spinMenLon_);
    layMen->addWidget(btnRegMen);

    topRow->addWidget(grpNeg);
    topRow->addWidget(grpItem);
    topRow->addWidget(grpCli);
    topRow->addWidget(grpMen);
    root->addLayout(topRow);

    // Cálculo GPS distancia y tarifa
    auto* distRow = new QHBoxLayout();
    comboDistNeg_ = new QComboBox(tab);
    comboDistCli_ = new QComboBox(tab);
    auto* btnCalcDist = new QPushButton("Trazar Ruta y Calcular Tarifa", tab);
    lblDistanciaTarifa_ = new QLabel("Distancia: -- km | Tarifa: S/ --", tab);
    lblDistanciaTarifa_->setObjectName("BadgeInfo");

    distRow->addWidget(new QLabel("Negocio:", tab));
    distRow->addWidget(comboDistNeg_);
    distRow->addWidget(new QLabel("Cliente:", tab));
    distRow->addWidget(comboDistCli_);
    distRow->addWidget(btnCalcDist);
    distRow->addWidget(lblDistanciaTarifa_);
    distRow->addStretch();
    root->addLayout(distRow);

    // Mapa interactivo + Tablas de entidades
    auto* midSection = new QHBoxLayout();
    midSection->setSpacing(10);

    auto* mapaBox = new QGroupBox("Mapa GPS en Tiempo Real (Puno)", tab);
    auto* mapaLay = new QVBoxLayout(mapaBox);
    mapaWidget_ = new MapaWidget(mapaBox);
    mapaLay->addWidget(mapaWidget_);

    auto* tablesCol = new QVBoxLayout();
    tablesCol->setSpacing(6);

    tablaNegocios_ = new QTableWidget(0, 4, tab);
    tablaNegocios_->setHorizontalHeaderLabels({"ID", "Negocio", "GPS", "Items"});
    configurarTablaBonita(tablaNegocios_);
    tablaNegocios_->setMaximumHeight(130);

    tablaClientes_ = new QTableWidget(0, 3, tab);
    tablaClientes_->setHorizontalHeaderLabels({"ID", "Cliente", "GPS"});
    configurarTablaBonita(tablaClientes_);
    tablaClientes_->setMaximumHeight(120);

    tablaMensajeros_ = new QTableWidget(0, 5, tab);
    tablaMensajeros_->setHorizontalHeaderLabels({"ID", "Mensajero", "Vehiculo", "GPS", "Estado"});
    configurarTablaBonita(tablaMensajeros_);
    tablaMensajeros_->setMaximumHeight(130);

    tablesCol->addWidget(tablaNegocios_);
    tablesCol->addWidget(tablaClientes_);
    tablesCol->addWidget(tablaMensajeros_);

    midSection->addWidget(mapaBox, 3);
    midSection->addLayout(tablesCol, 2);
    root->addLayout(midSection);

    connect(btnRegNeg, &QPushButton::clicked, this, &MainWindow::onRegistrarNegocio);
    connect(btnAddItem, &QPushButton::clicked, this, &MainWindow::onAgregarItemMenu);
    connect(btnRegCli, &QPushButton::clicked, this, &MainWindow::onRegistrarCliente);
    connect(btnRegMen, &QPushButton::clicked, this, &MainWindow::onRegistrarMensajero);
    connect(btnCalcDist, &QPushButton::clicked, this, &MainWindow::onCalcularDistancia);
    connect(comboDistNeg_, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this](int) { refrescarMapa(); });
    connect(comboDistCli_, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this](int) { refrescarMapa(); });
    connect(mapaWidget_, &MapaWidget::ubicacionClickeada,
            this, &MainWindow::onMapaClickeado);

    return tab;
}

void MainWindow::onMapaClickeado(double lat, double lon) {
    if (!editNegNombre_->text().trimmed().isEmpty()) {
        spinNegLat_->setValue(lat);
        spinNegLon_->setValue(lon);
        lblDistanciaTarifa_->setText(
            QString("GPS capturado para Negocio: (%1, %2)").arg(lat, 0, 'f', 5).arg(lon, 0, 'f', 5));
    } else if (!editCliNombre_->text().trimmed().isEmpty()) {
        spinCliLat_->setValue(lat);
        spinCliLon_->setValue(lon);
        lblDistanciaTarifa_->setText(
            QString("GPS capturado para Cliente: (%1, %2)").arg(lat, 0, 'f', 5).arg(lon, 0, 'f', 5));
    } else if (!editMenNombre_->text().trimmed().isEmpty()) {
        spinMenLat_->setValue(lat);
        spinMenLon_->setValue(lon);
        lblDistanciaTarifa_->setText(
            QString("GPS capturado para Mensajero: (%1, %2)").arg(lat, 0, 'f', 5).arg(lon, 0, 'f', 5));
    } else {
        spinNegLat_->setValue(lat);
        spinNegLon_->setValue(lon);
        lblDistanciaTarifa_->setText(
            QString("Coordenada en mapa: (%1, %2)").arg(lat, 0, 'f', 5).arg(lon, 0, 'f', 5));
    }
}

void MainWindow::refrescarMapa() {
    const auto& sis = controller_.sistema();
    mapaWidget_->actualizarDatos(sis.negocios(), sis.clientes(), sis.mensajeros());

    int negId = (comboDistNeg_ && comboDistNeg_->currentIndex() >= 0)
                    ? comboDistNeg_->currentData().toInt()
                    : -1;
    int cliId = (comboDistCli_ && comboDistCli_->currentIndex() >= 0)
                    ? comboDistCli_->currentData().toInt()
                    : -1;

    int menCercanoId = -1;
    Negocio* neg = controller_.sistemaMutable().buscarNegocio(negId);
    if (neg) {
        Mensajero* m = controller_.sistemaMutable().mensajeroMasCercano(neg->ubicacion());
        if (m) menCercanoId = m->id();
    }
    mapaWidget_->setRutaActiva(negId, cliId, menCercanoId);
}

QWidget* MainWindow::crearTabOrdenes() {
    auto* tab = new QWidget(this);
    auto* root = new QVBoxLayout(tab);
    root->setSpacing(10);

    // Selección de Cliente, Negocio y Carrito
    auto* selRow = new QHBoxLayout();
    comboOrdenCli_ = new QComboBox(tab);
    comboOrdenNeg_ = new QComboBox(tab);
    comboMenuItems_ = new QComboBox(tab);
    spinCantidad_ = new QSpinBox(tab);
    spinCantidad_->setRange(1, 50);
    spinCantidad_->setValue(1);
    auto* btnAddCarrito = new QPushButton("Agregar al Carrito", tab);
    auto* btnLimpiarCarrito = new QPushButton("Vaciar Carrito", tab);
    btnLimpiarCarrito->setProperty("secondary", true);
    auto* btnCrearOrden = new QPushButton("Crear Orden", tab);

    selRow->addWidget(new QLabel("Cliente:", tab));
    selRow->addWidget(comboOrdenCli_);
    selRow->addWidget(new QLabel("Negocio:", tab));
    selRow->addWidget(comboOrdenNeg_);
    selRow->addWidget(new QLabel("Item:", tab));
    selRow->addWidget(comboMenuItems_);
    selRow->addWidget(new QLabel("Cant:", tab));
    selRow->addWidget(spinCantidad_);
    selRow->addWidget(btnAddCarrito);
    selRow->addWidget(btnLimpiarCarrito);
    selRow->addWidget(btnCrearOrden);
    root->addLayout(selRow);

    // Menú disponible y carrito actual
    auto* midRow = new QHBoxLayout();
    midRow->setSpacing(10);

    auto* menuBox = new QGroupBox("Menu del Negocio", tab);
    auto* menuLay = new QVBoxLayout(menuBox);
    tablaMenuNegocio_ = new QTableWidget(0, 3, menuBox);
    tablaMenuNegocio_->setHorizontalHeaderLabels({"ID", "Item del Menu", "Precio (S/)"});
    configurarTablaBonita(tablaMenuNegocio_);
    menuLay->addWidget(tablaMenuNegocio_);

    auto* carritoBox = new QGroupBox("Carrito Actual", tab);
    auto* carritoLay = new QVBoxLayout(carritoBox);
    tablaCarrito_ = new QTableWidget(0, 4, carritoBox);
    tablaCarrito_->setHorizontalHeaderLabels({"Item", "Cant.", "P. Unit.", "Subtotal"});
    configurarTablaBonita(tablaCarrito_);
    lblSubtotalCarrito_ = new QLabel("Subtotal carrito: S/ 0.00", carritoBox);
    lblSubtotalCarrito_->setObjectName("BadgeTotal");
    carritoLay->addWidget(tablaCarrito_);
    carritoLay->addWidget(lblSubtotalCarrito_);

    midRow->addWidget(menuBox);
    midRow->addWidget(carritoBox);
    root->addLayout(midRow);

    // Filtro y ciclo de vida de órdenes
    auto* ordControls = new QHBoxLayout();
    comboFiltroEstado_ = new QComboBox(tab);
    comboFiltroEstado_->addItem("Todos los estados", -1);
    comboFiltroEstado_->addItem("Pendiente", 0);
    comboFiltroEstado_->addItem("Preparando", 1);
    comboFiltroEstado_->addItem("En camino", 2);
    comboFiltroEstado_->addItem("Entregado", 3);

    spinOrdenAvanzarId_ = new QSpinBox(tab);
    spinOrdenAvanzarId_->setRange(1, 999999);
    auto* btnAvanzar = new QPushButton("Avanzar Estado Orden", tab);

    ordControls->addWidget(new QLabel("Filtrar ordenes:", tab));
    ordControls->addWidget(comboFiltroEstado_);
    ordControls->addStretch();
    ordControls->addWidget(new QLabel("ID Orden:", tab));
    ordControls->addWidget(spinOrdenAvanzarId_);
    ordControls->addWidget(btnAvanzar);
    root->addLayout(ordControls);

    tablaOrdenes_ = new QTableWidget(0, 8, tab);
    tablaOrdenes_->setHorizontalHeaderLabels(
        {"ID", "Cliente", "Negocio", "Mensajero", "Dist. (km)", "Envio (S/)", "Total (S/)", "Estado"});
    configurarTablaBonita(tablaOrdenes_);
    root->addWidget(tablaOrdenes_);

    connect(comboOrdenNeg_, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onCambioNegocioOrden);
    connect(btnAddCarrito, &QPushButton::clicked, this, &MainWindow::onAgregarAlCarrito);
    connect(btnLimpiarCarrito, &QPushButton::clicked, this, &MainWindow::onLimpiarCarrito);
    connect(btnCrearOrden, &QPushButton::clicked, this, &MainWindow::onCrearOrden);
    connect(btnAvanzar, &QPushButton::clicked, this, &MainWindow::onAvanzarOrden);
    connect(comboFiltroEstado_, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onCambiarFiltroEstado);

    return tab;
}

QWidget* MainWindow::crearTabPersistencia() {
    auto* tab = new QWidget(this);
    auto* root = new QVBoxLayout(tab);
    root->setSpacing(10);

    auto* btnRow = new QHBoxLayout();
    auto* btnSaveDb = new QPushButton("Guardar en SQLite3", tab);
    auto* btnLoadDb = new QPushButton("Cargar desde SQLite3", tab);
    btnLoadDb->setProperty("secondary", true);
    auto* btnSaveTxt = new QPushButton("Serializar a Archivo (.txt)", tab);
    auto* btnLoadTxt = new QPushButton("Deserializar desde Archivo (.txt)", tab);
    btnLoadTxt->setProperty("secondary", true);
    auto* btnRefreshSer = new QPushButton("Ver Texto Serializado", tab);
    btnRefreshSer->setProperty("secondary", true);

    btnRow->addWidget(btnSaveDb);
    btnRow->addWidget(btnLoadDb);
    btnRow->addWidget(btnSaveTxt);
    btnRow->addWidget(btnLoadTxt);
    btnRow->addWidget(btnRefreshSer);
    root->addLayout(btnRow);

    lblEstadoPersistencia_ = new QLabel("Listo.", tab);
    lblEstadoPersistencia_->setObjectName("BadgeInfo");
    root->addWidget(lblEstadoPersistencia_);

    txtSerializado_ = new QPlainTextEdit(tab);
    txtSerializado_->setReadOnly(true);
    txtSerializado_->setFont(QFont("Consolas", 10));
    root->addWidget(txtSerializado_);

    connect(btnSaveDb, &QPushButton::clicked, this, &MainWindow::onGuardarSqlite);
    connect(btnLoadDb, &QPushButton::clicked, this, &MainWindow::onCargarSqlite);
    connect(btnSaveTxt, &QPushButton::clicked, this, &MainWindow::onGuardarArchivo);
    connect(btnLoadTxt, &QPushButton::clicked, this, &MainWindow::onCargarArchivo);
    connect(btnRefreshSer, &QPushButton::clicked, this, &MainWindow::onRefrescarSerializado);

    return tab;
}

void MainWindow::onRegistrarNegocio() {
    string msg;
    if (!controller_.registrarNegocio(editNegNombre_->text().trimmed().toStdString(),
                                      spinNegLat_->value(), spinNegLon_->value(), msg)) {
        QMessageBox::warning(this, "Validacion", QString::fromStdString(msg));
        return;
    }
    editNegNombre_->clear();
    refrescarTodo();
    QMessageBox::information(this, "Registro", QString::fromStdString(msg));
}

void MainWindow::onAgregarItemMenu() {
    if (comboNegMenu_->currentIndex() < 0) return;
    int negId = comboNegMenu_->currentData().toInt();
    string msg;
    if (!controller_.agregarItemMenu(negId, editItemNombre_->text().trimmed().toStdString(),
                                     spinItemPrecio_->value(), msg)) {
        QMessageBox::warning(this, "Validacion", QString::fromStdString(msg));
        return;
    }
    editItemNombre_->clear();
    refrescarTodo();
    QMessageBox::information(this, "Menu", QString::fromStdString(msg));
}

void MainWindow::onRegistrarCliente() {
    string msg;
    if (!controller_.registrarCliente(editCliNombre_->text().trimmed().toStdString(),
                                      spinCliLat_->value(), spinCliLon_->value(), msg)) {
        QMessageBox::warning(this, "Validacion", QString::fromStdString(msg));
        return;
    }
    editCliNombre_->clear();
    refrescarTodo();
    QMessageBox::information(this, "Registro", QString::fromStdString(msg));
}

void MainWindow::onRegistrarMensajero() {
    string msg;
    if (!controller_.registrarMensajero(editMenNombre_->text().trimmed().toStdString(),
                                        spinMenLat_->value(), spinMenLon_->value(),
                                        editMenVehiculo_->text().trimmed().toStdString(),
                                        editMenPlaca_->text().trimmed().toStdString(), msg)) {
        QMessageBox::warning(this, "Validacion", QString::fromStdString(msg));
        return;
    }
    editMenNombre_->clear();
    editMenVehiculo_->clear();
    editMenPlaca_->clear();
    refrescarTodo();
    QMessageBox::information(this, "Registro", QString::fromStdString(msg));
}

void MainWindow::onCalcularDistancia() {
    if (comboDistNeg_->currentIndex() < 0 || comboDistCli_->currentIndex() < 0) return;
    int negId = comboDistNeg_->currentData().toInt();
    int cliId = comboDistCli_->currentData().toInt();
    double km = 0.0, tarifa = 0.0;
    string err;
    if (!controller_.calcularDistanciaYTarifa(negId, cliId, km, tarifa, err)) {
        QMessageBox::warning(this, "Calculo GPS", QString::fromStdString(err));
        return;
    }
    refrescarMapa();
    lblDistanciaTarifa_->setText(
        QString("Distancia: %1 km | Tarifa estimada: S/ %2")
            .arg(km, 0, 'f', 2)
            .arg(tarifa, 0, 'f', 2));
}

void MainWindow::onCambioNegocioOrden(int) {
    carritoActual_.clear();
    refrescarTablaMenuNegocio();
    refrescarTablaCarrito();
}

void MainWindow::onAgregarAlCarrito() {
    if (comboOrdenNeg_->currentIndex() < 0 || comboMenuItems_->currentIndex() < 0) return;
    int negId = comboOrdenNeg_->currentData().toInt();
    int itemId = comboMenuItems_->currentData().toInt();
    int cant = spinCantidad_->value();

    Negocio* neg = controller_.sistemaMutable().buscarNegocio(negId);
    if (!neg) return;
    const ItemMenu* item = neg->buscarItem(itemId);
    if (!item) return;

    LineaOrden lo;
    lo.itemId = item->id;
    lo.nombre = item->nombre;
    lo.cantidad = cant;
    lo.precio = item->precio;
    carritoActual_.push_back(lo);
    refrescarTablaCarrito();
}

void MainWindow::onLimpiarCarrito() {
    carritoActual_.clear();
    refrescarTablaCarrito();
}

void MainWindow::onCrearOrden() {
    if (comboOrdenCli_->currentIndex() < 0 || comboOrdenNeg_->currentIndex() < 0) return;
    int cliId = comboOrdenCli_->currentData().toInt();
    int negId = comboOrdenNeg_->currentData().toInt();

    int menId = 0;
    string menNombre, msg;
    double total = 0.0;
    if (!controller_.crearOrden(cliId, negId, carritoActual_, menId, menNombre, total, msg)) {
        QMessageBox::warning(this, "Orden no creada", QString::fromStdString(msg));
        return;
    }

    carritoActual_.clear();
    refrescarTodo();
    QMessageBox::information(
        this, "Orden creada",
        QString("%1\nTotal a pagar: S/ %2")
            .arg(QString::fromStdString(msg))
            .arg(total, 0, 'f', 2));
}

void MainWindow::onAvanzarOrden() {
    int idOrden = spinOrdenAvanzarId_->value();
    string msg;
    if (!controller_.avanzarEstadoOrden(idOrden, msg)) {
        QMessageBox::warning(this, "Estado de orden", QString::fromStdString(msg));
        return;
    }
    refrescarTodo();
    QMessageBox::information(this, "Estado actualizado", QString::fromStdString(msg));
}

void MainWindow::onCambiarFiltroEstado(int) {
    refrescarTablaOrdenes();
}

void MainWindow::onGuardarSqlite() {
    string msg;
    bool ok = controller_.guardarEnSqlite(msg);
    lblEstadoPersistencia_->setText(QString::fromStdString(msg));
    if (ok) QMessageBox::information(this, "SQLite3", QString::fromStdString(msg));
    else QMessageBox::warning(this, "SQLite3", QString::fromStdString(msg));
}

void MainWindow::onCargarSqlite() {
    string msg;
    bool ok = controller_.cargarDesdeSqlite(msg);
    lblEstadoPersistencia_->setText(QString::fromStdString(msg));
    if (ok) {
        refrescarTodo();
        QMessageBox::information(this, "SQLite3", QString::fromStdString(msg));
    } else {
        QMessageBox::warning(this, "SQLite3", QString::fromStdString(msg));
    }
}

void MainWindow::onGuardarArchivo() {
    string msg;
    bool ok = controller_.guardarEnArchivo(msg);
    lblEstadoPersistencia_->setText(QString::fromStdString(msg));
    onRefrescarSerializado();
    if (ok) QMessageBox::information(this, "Serializacion", QString::fromStdString(msg));
    else QMessageBox::warning(this, "Serializacion", QString::fromStdString(msg));
}

void MainWindow::onCargarArchivo() {
    string msg;
    bool ok = controller_.cargarDesdeArchivo(msg);
    lblEstadoPersistencia_->setText(QString::fromStdString(msg));
    if (ok) {
        refrescarTodo();
        QMessageBox::information(this, "Deserializacion", QString::fromStdString(msg));
    } else {
        QMessageBox::warning(this, "Deserializacion", QString::fromStdString(msg));
    }
}

void MainWindow::onRefrescarSerializado() {
    txtSerializado_->setPlainText(QString::fromStdString(controller_.obtenerVistaSerializada()));
}

void MainWindow::refrescarCombos() {
    const auto& sis = controller_.sistema();

    auto llenarCombosNegocio = [&](QComboBox* cb) {
        int prevId = cb->currentData().toInt();
        cb->clear();
        for (const auto& n : sis.negocios()) {
            cb->addItem(QString("#%1 - %2").arg(n.id()).arg(QString::fromStdString(n.nombre())), n.id());
        }
        int idx = cb->findData(prevId);
        if (idx >= 0) cb->setCurrentIndex(idx);
    };

    auto llenarCombosCliente = [&](QComboBox* cb) {
        int prevId = cb->currentData().toInt();
        cb->clear();
        for (const auto& c : sis.clientes()) {
            cb->addItem(QString("#%1 - %2").arg(c.id()).arg(QString::fromStdString(c.nombre())), c.id());
        }
        int idx = cb->findData(prevId);
        if (idx >= 0) cb->setCurrentIndex(idx);
    };

    llenarCombosNegocio(comboNegMenu_);
    llenarCombosNegocio(comboDistNeg_);
    llenarCombosNegocio(comboOrdenNeg_);
    llenarCombosCliente(comboDistCli_);
    llenarCombosCliente(comboOrdenCli_);

    refrescarTablaMenuNegocio();
}

void MainWindow::refrescarTablasEntidades() {
    const auto& sis = controller_.sistema();

    tablaNegocios_->setRowCount(static_cast<int>(sis.negocios().size()));
    for (int i = 0; i < static_cast<int>(sis.negocios().size()); ++i) {
        const auto& n = sis.negocios()[i];
        tablaNegocios_->setItem(i, 0, new QTableWidgetItem(QString::number(n.id())));
        tablaNegocios_->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(n.nombre())));
        tablaNegocios_->setItem(
            i, 2, new QTableWidgetItem(QString("(%1, %2)").arg(n.ubicacion().lat, 0, 'f', 4).arg(n.ubicacion().lon, 0, 'f', 4)));
        tablaNegocios_->setItem(i, 3, new QTableWidgetItem(QString::number(n.menu().size())));
    }

    tablaClientes_->setRowCount(static_cast<int>(sis.clientes().size()));
    for (int i = 0; i < static_cast<int>(sis.clientes().size()); ++i) {
        const auto& c = sis.clientes()[i];
        tablaClientes_->setItem(i, 0, new QTableWidgetItem(QString::number(c.id())));
        tablaClientes_->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(c.nombre())));
        tablaClientes_->setItem(
            i, 2, new QTableWidgetItem(QString("(%1, %2)").arg(c.ubicacion().lat, 0, 'f', 4).arg(c.ubicacion().lon, 0, 'f', 4)));
    }

    tablaMensajeros_->setRowCount(static_cast<int>(sis.mensajeros().size()));
    for (int i = 0; i < static_cast<int>(sis.mensajeros().size()); ++i) {
        const auto& m = sis.mensajeros()[i];
        tablaMensajeros_->setItem(i, 0, new QTableWidgetItem(QString::number(m.id())));
        tablaMensajeros_->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(m.nombre())));
        tablaMensajeros_->setItem(
            i, 2, new QTableWidgetItem(QString("%1 [%2]")
                                     .arg(QString::fromStdString(m.vehiculo().tipo))
                                     .arg(QString::fromStdString(m.vehiculo().placa))));
        tablaMensajeros_->setItem(
            i, 3, new QTableWidgetItem(QString("(%1, %2)").arg(m.ubicacion().lat, 0, 'f', 4).arg(m.ubicacion().lon, 0, 'f', 4)));

        auto* itemEst = new QTableWidgetItem(m.disponible() ? "DISPONIBLE" : "OCUPADO");
        itemEst->setForeground(QBrush(m.disponible() ? QColor(0x047857) : QColor(0xB91C1C)));
        itemEst->setFont(QFont("Segoe UI", 9, QFont::Bold));
        tablaMensajeros_->setItem(i, 4, itemEst);
    }
}

void MainWindow::refrescarTablaMenuNegocio() {
    comboMenuItems_->clear();
    tablaMenuNegocio_->setRowCount(0);

    if (comboOrdenNeg_->currentIndex() < 0) return;
    int negId = comboOrdenNeg_->currentData().toInt();
    Negocio* neg = controller_.sistemaMutable().buscarNegocio(negId);
    if (!neg) return;

    const auto& items = neg->menu();
    tablaMenuNegocio_->setRowCount(static_cast<int>(items.size()));
    for (int i = 0; i < static_cast<int>(items.size()); ++i) {
        const auto& it = items[i];
        comboMenuItems_->addItem(
            QString("%1 (S/ %2)").arg(QString::fromStdString(it.nombre)).arg(it.precio, 0, 'f', 2),
            it.id);

        tablaMenuNegocio_->setItem(i, 0, new QTableWidgetItem(QString::number(it.id)));
        tablaMenuNegocio_->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(it.nombre)));
        tablaMenuNegocio_->setItem(i, 2, new QTableWidgetItem(QString::number(it.precio, 'f', 2)));
    }
}

void MainWindow::refrescarTablaCarrito() {
    tablaCarrito_->setRowCount(static_cast<int>(carritoActual_.size()));
    double sub = 0.0;
    for (int i = 0; i < static_cast<int>(carritoActual_.size()); ++i) {
        const auto& l = carritoActual_[i];
        double lineaSub = l.cantidad * l.precio;
        sub += lineaSub;
        tablaCarrito_->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(l.nombre)));
        tablaCarrito_->setItem(i, 1, new QTableWidgetItem(QString::number(l.cantidad)));
        tablaCarrito_->setItem(i, 2, new QTableWidgetItem(QString::number(l.precio, 'f', 2)));
        tablaCarrito_->setItem(i, 3, new QTableWidgetItem(QString::number(lineaSub, 'f', 2)));
    }
    lblSubtotalCarrito_->setText(QString("Subtotal carrito: S/ %1").arg(sub, 0, 'f', 2));
}

void MainWindow::refrescarTablaOrdenes() {
    int filtro = comboFiltroEstado_->currentData().toInt();
    vector<Orden> lista = controller_.filtrarOrdenesPorEstado(filtro);

    tablaOrdenes_->setRowCount(static_cast<int>(lista.size()));
    for (int i = 0; i < static_cast<int>(lista.size()); ++i) {
        const auto& o = lista[i];
        Cliente* c = controller_.sistemaMutable().buscarCliente(o.clienteId());
        Negocio* n = controller_.sistemaMutable().buscarNegocio(o.negocioId());
        Mensajero* m = controller_.sistemaMutable().buscarMensajero(o.mensajeroId());

        tablaOrdenes_->setItem(i, 0, new QTableWidgetItem(QString::number(o.id())));
        tablaOrdenes_->setItem(i, 1, new QTableWidgetItem(c ? QString::fromStdString(c->nombre()) : QString::number(o.clienteId())));
        tablaOrdenes_->setItem(i, 2, new QTableWidgetItem(n ? QString::fromStdString(n->nombre()) : QString::number(o.negocioId())));
        tablaOrdenes_->setItem(i, 3, new QTableWidgetItem(m ? QString::fromStdString(m->nombre()) : QString::number(o.mensajeroId())));
        tablaOrdenes_->setItem(i, 4, new QTableWidgetItem(QString::number(o.distanciaKm(), 'f', 2)));
        tablaOrdenes_->setItem(i, 5, new QTableWidgetItem(QString::number(o.tarifa(), 'f', 2)));
        tablaOrdenes_->setItem(i, 6, new QTableWidgetItem(QString::number(o.total(), 'f', 2)));

        auto* itemEstadoOrd = new QTableWidgetItem(QString::fromStdString(estadoATexto(o.estado())));
        QColor colorEst(0x475569);
        if (o.estado() == EstadoOrden::Pendiente) colorEst = QColor(0xB45309);
        else if (o.estado() == EstadoOrden::Preparando) colorEst = QColor(0x1D4ED8);
        else if (o.estado() == EstadoOrden::EnCamino) colorEst = QColor(0xC2410C);
        else if (o.estado() == EstadoOrden::Entregado) colorEst = QColor(0x047857);
        itemEstadoOrd->setForeground(QBrush(colorEst));
        itemEstadoOrd->setFont(QFont("Segoe UI", 9, QFont::Bold));
        tablaOrdenes_->setItem(i, 7, itemEstadoOrd);
    }
}

void MainWindow::refrescarTodo() {
    refrescarCombos();
    refrescarTablasEntidades();
    refrescarTablaCarrito();
    refrescarTablaOrdenes();
    refrescarMapa();
    onRefrescarSerializado();
}
