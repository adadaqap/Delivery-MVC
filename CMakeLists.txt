cmake_minimum_required(VERSION 3.16)
project(DeliveryMVC VERSION 0.1 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

set(PROJECT_SOURCES
    src/main.cpp
    src/model/ModeloDelivery.h
    src/model/ModeloDelivery.cpp
    src/persistence/RepositorioArchivo.h
    src/persistence/RepositorioArchivo.cpp
    src/persistence/DatabaseManager.h
    src/persistence/DatabaseManager.cpp
    src/controller/DeliveryController.h
    src/controller/DeliveryController.cpp
    src/ui/AppTheme.h
    src/ui/MapaWidget.h
    src/ui/MapaWidget.cpp
    src/ui/LoginDialog.h
    src/ui/LoginDialog.cpp
    src/ui/MainWindow.h
    src/ui/MainWindow.cpp
    third_party/sqlite3/sqlite3.h
    third_party/sqlite3/sqlite3.c
)

qt_add_executable(DeliveryMVC
    ${PROJECT_SOURCES}
    src/ui/MapaWidget.h src/ui/MapaWidget.cpp
)

target_include_directories(DeliveryMVC PRIVATE
    src
    src/model
    src/persistence
    src/controller
    src/ui
    third_party/sqlite3
)

target_link_libraries(DeliveryMVC PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
