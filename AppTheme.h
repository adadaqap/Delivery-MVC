#ifndef APPTHEME_H
#define APPTHEME_H

#include <QString>

namespace AppTheme {

inline QString obtenerEstiloGlobal() {
    return R"(
        /* Fondo general y tipografía */
        QWidget {
            background-color: #F4F6F9;
            color: #1E293B;
            font-family: "Segoe UI", Arial, sans-serif;
            font-size: 13px;
        }

        /* Encabezado superior personalizado */
        QFrame#HeaderBanner {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                                        stop:0 #FF5A36, stop:1 #FF8C42);
            border-radius: 10px;
            padding: 10px;
        }
        QLabel#HeaderTitle {
            background: transparent;
            color: #FFFFFF;
            font-size: 18px;
            font-weight: bold;
        }
        QLabel#HeaderSubtitle {
            background: transparent;
            color: #FFF3EE;
            font-size: 12px;
        }

        /* Pestañas (QTabWidget) */
        QTabWidget::pane {
            border: 1px solid #E2E8F0;
            background-color: #F8FAFC;
            border-radius: 8px;
            top: -1px;
        }
        QTabBar::tab {
            background-color: #E2E8F0;
            color: #475569;
            padding: 9px 18px;
            margin-right: 4px;
            border-top-left-radius: 8px;
            border-top-right-radius: 8px;
            font-weight: 600;
        }
        QTabBar::tab:selected {
            background-color: #FFFFFF;
            color: #FF5A36;
            border-bottom: 2px solid #FF5A36;
        }
        QTabBar::tab:hover:!selected {
            background-color: #CBD5E1;
        }

        /* Tarjetas / GroupBox */
        QGroupBox {
            background-color: #FFFFFF;
            border: 1px solid #E2E8F0;
            border-radius: 10px;
            margin-top: 14px;
            padding: 14px 10px 10px 10px;
            font-weight: bold;
            color: #0F172A;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            subcontrol-position: top left;
            left: 12px;
            padding: 2px 8px;
            background-color: #FFF1ED;
            color: #E04826;
            border-radius: 5px;
        }

        /* Inputs, SpinBoxes y Combos */
        QLineEdit, QSpinBox, QDoubleSpinBox, QComboBox, QPlainTextEdit {
            background-color: #FFFFFF;
            border: 1px solid #CBD5E1;
            border-radius: 6px;
            padding: 6px 8px;
            color: #1E293B;
        }
        QLineEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus, QComboBox:focus {
            border: 1.5px solid #FF5A36;
            background-color: #FFFDFC;
        }

        /* Botones principales */
        QPushButton {
            background-color: #FF5A36;
            color: #FFFFFF;
            border: none;
            border-radius: 6px;
            padding: 7px 14px;
            font-weight: 600;
        }
        QPushButton:hover {
            background-color: #E04826;
        }
        QPushButton:pressed {
            background-color: #C73B1C;
        }

        /* Botones secundarios */
        QPushButton[secondary="true"] {
            background-color: #E2E8F0;
            color: #1E293B;
        }
        QPushButton[secondary="true"]:hover {
            background-color: #CBD5E1;
        }

        /* Tablas */
        QTableWidget {
            background-color: #FFFFFF;
            alternate-background-color: #F8FAFC;
            border: 1px solid #E2E8F0;
            border-radius: 8px;
            gridline-color: #F1F5F9;
            selection-background-color: #FFE4DC;
            selection-color: #1E293B;
        }
        QHeaderView::section {
            background-color: #1E293B;
            color: #FFFFFF;
            padding: 7px;
            border: none;
            font-weight: 600;
        }
        QTableWidget::item {
            padding: 5px;
        }

        /* Badges de resultado */
        QLabel#BadgeInfo {
            background-color: #EFF6FF;
            color: #1D4ED8;
            border: 1px solid #BFDBFE;
            border-radius: 6px;
            padding: 6px 10px;
            font-weight: 600;
        }
        QLabel#BadgeTotal {
            background-color: #ECFDF5;
            color: #047857;
            border: 1px solid #A7F3D0;
            border-radius: 6px;
            padding: 6px 10px;
            font-weight: bold;
        }
    )";
}

} // namespace AppTheme

#endif // APPTHEME_H
