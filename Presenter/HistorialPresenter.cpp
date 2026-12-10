#include "HistorialPresenter.h"

#include "BaseWindow.h"
#include "Controller/Aplicacion.h"
#include "HistorialPage.h"

namespace {

QString textoLocal(const std::string& texto) {
    return QString::fromLocal8Bit(texto.c_str());
}

void cargarHistorial(Aplicacion& backend, BaseWindow* ventana, HistorialPage* pagina,
                     const FiltrosHistorial& filtros) {
    if (!pagina) return;
    if (!ventana) ventana = BaseWindow::de(pagina);

    std::vector<HistorialDTO> historial;
    const ResultadoDTO resultado = backend.acceso().consultarHistorialPorFiltros(
        filtros.fecha.toString("yyyy-MM-dd").toStdString(),
        filtros.zona.toLocal8Bit().toStdString(),
        filtros.operador.toLocal8Bit().toStdString(),
        filtros.turno.toLocal8Bit().toStdString(),
        historial);

    if (!resultado.exito) {
        if (ventana) ventana->mostrarMensaje(textoLocal(resultado.mensaje), true);
        return;
    }

    QVector<AccesoFila> filas;
    filas.reserve(static_cast<int>(historial.size()));
    for (const HistorialDTO& registro : historial) {
        filas.append({textoLocal(registro.nombreBeneficiario),
                      textoLocal(registro.identificadorInstitucional),
                      textoLocal(registro.placa),
                      textoLocal(registro.horaEntrada),
                      textoLocal(registro.horaSalida),
                      textoLocal(registro.fecha)});
    }
    pagina->setRegistros(filas);
}

}  // namespace

HistorialPresenter::HistorialPresenter(Aplicacion& backend, BaseWindow* ventana, HistorialPage* pagina)
    : PresenterBase(backend, ventana), pagina(pagina) {
}

void HistorialPresenter::enlazarSenales() {
    if (!pagina) return;
    Aplicacion* appBackend = &backend;
    BaseWindow* win = ventana;
    HistorialPage* pag = pagina;
    QObject::connect(pagina, &HistorialPage::filtrosCambiados, pagina,
                     [appBackend, win, pag](const FiltrosHistorial& filtros) {
        cargarHistorial(*appBackend, win, pag, filtros);
    });
}

void HistorialPresenter::cargar() {
    if (!pagina) return;
    std::vector<std::string> zonas;
    std::vector<std::string> operadores;
    std::vector<std::string> turnos;
    const ResultadoDTO resultado = backend.acceso().consultarOpcionesHistorial(
        zonas, operadores, turnos);

    BaseWindow* win = ventana ? ventana : BaseWindow::de(pagina);
    if (!resultado.exito) {
        if (win) win->mostrarMensaje(aTexto(resultado.mensaje), true);
        return;
    }

    QStringList zonasQt;
    QStringList operadoresQt;
    QStringList turnosQt;
    for (const std::string& zona : zonas) zonasQt.append(aTexto(zona));
    for (const std::string& operador : operadores) operadoresQt.append(aTexto(operador));
    for (const std::string& turno : turnos) turnosQt.append(aTexto(turno));
    pagina->setOpcionesFiltros(zonasQt, operadoresQt, turnosQt);

    cargarHistorial(backend, win, pagina, pagina->filtros());
}

void conectarHistorial(Aplicacion& backend, HistorialPage* pagina) {
    HistorialPresenter presenter(backend, BaseWindow::de(pagina), pagina);
    presenter.conectar();
}
