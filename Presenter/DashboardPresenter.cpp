#include "DashboardPresenter.h"

#include <QDate>
#include <QTime>
#include <QTimer>
#include <vector>

#include "BaseWindow.h"
#include "DashboardPage.h"
#include "Controller/Aplicacion.h"

namespace {

// "AAAA-MM-DD HH:MM:SS" -> "HH:MM h" si es de hoy, o "DD/MM HH:MM h" si es de otro dia
QString horaMovimiento(const std::string& fechaHora) {
    const QString texto = QString::fromStdString(fechaHora);
    const QString hora = texto.mid(11, 5);
    if (texto.left(10) == QDate::currentDate().toString("yyyy-MM-dd")) {
        return hora + " h";
    }
    return texto.mid(8, 2) + "/" + texto.mid(5, 2) + " " + hora + " h";
}

void actualizarDashboard(Aplicacion& backend, DashboardPage* pagina, BaseWindow* ventana) {
    if (!pagina) return;
    if (!ventana) ventana = BaseWindow::de(pagina);

    ResumenDTO resumen;
    const ResultadoDTO resultadoResumen = backend.dashboard().resumen(resumen);
    if (resultadoResumen.exito) {
        DashboardResumen r;
        r.vehiculosDentro = QString::fromStdString(resumen.vehiculosDentro).toInt();
        r.entradasHoy = QString::fromStdString(resumen.entradasHoy).toInt();
        r.salidasHoy = QString::fromStdString(resumen.salidasHoy).toInt();
        r.cajonesDisponibles = QString::fromStdString(resumen.cajonesLibres).toInt();
        r.cajonesOcupados = QString::fromStdString(resumen.cajonesOcupados).toInt();
        r.solicitudesPendientes = QString::fromStdString(resumen.solicitudesPendientes).toInt();
        r.incidenciasActivas = QString::fromStdString(resumen.incidenciasActivas).toInt();
        r.actualizacion = QTime::currentTime().toString("HH:mm") + " h";
        pagina->setResumen(r);
    } else if (ventana) {
        ventana->mostrarMensaje(QString::fromLocal8Bit(resultadoResumen.mensaje.c_str()), true);
    }

    std::vector<MovimientoDTO> movimientos;
    const ResultadoDTO resultadoMovimientos = backend.dashboard().ultimosMovimientos(10, movimientos);
    if (resultadoMovimientos.exito) {
        QVector<MovimientoFila> filas;
        for (const MovimientoDTO& m : movimientos) {
            MovimientoFila f;
            f.folio = QString::fromStdString(m.idRegistro).rightJustified(4, '0');
            f.placa = QString::fromLocal8Bit(m.placa.c_str());
            f.beneficiario = QString::fromLocal8Bit(m.nombreBeneficiario.c_str());
            f.movimiento = QString::fromLocal8Bit(m.tipoMovimiento.c_str());
            f.hora = horaMovimiento(m.fechaHora);
            f.cajon = QString::fromLocal8Bit(m.numCajon.c_str());
            filas.append(f);
        }
        pagina->setMovimientos(filas);
    } else if (ventana) {
        ventana->mostrarMensaje(QString::fromLocal8Bit(resultadoMovimientos.mensaje.c_str()), true);
    }
}

}  // namespace

DashboardPresenter::DashboardPresenter(Aplicacion& backend, BaseWindow* ventana, DashboardPage* pagina)
    : PresenterBase(backend, ventana), pagina(pagina) {
}

void DashboardPresenter::enlazarSenales() {
    if (!pagina) return;
    // El temporizador es hijo de la pagina: se elimina junto con ella al cerrar sesion
    auto* reloj = new QTimer(pagina);
    Aplicacion* appBackend = &backend;
    DashboardPage* pag = pagina;
    BaseWindow* win = ventana;
    QObject::connect(reloj, &QTimer::timeout, pagina,
                     [appBackend, pag, win] { actualizarDashboard(*appBackend, pag, win); });
    reloj->start(30000);
}

void DashboardPresenter::cargar() {
    actualizarDashboard(backend, pagina, ventana);
}

void conectarDashboard(Aplicacion& backend, DashboardPage* pagina) {
    DashboardPresenter presenter(backend, BaseWindow::de(pagina), pagina);
    presenter.conectar();
}
