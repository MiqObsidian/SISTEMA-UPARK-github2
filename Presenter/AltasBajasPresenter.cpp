#include "AltasBajasPresenter.h"

#include "BaseWindow.h"
#include "Controller/Aplicacion.h"
#include "DTO/BeneficiarioDTO.h"
#include "AltasBajasPage.h"
#include "ViewTypes.h"

#include <QString>
#include <vector>

namespace {

QString textoLocal(const std::string& texto) {
    return QString::fromLocal8Bit(texto.c_str());
}

void cargarBeneficiarios(Aplicacion& backend, BaseWindow* ventana, AltasBajasPage* pagina) {
    if (!pagina) return;
    std::vector<BeneficiarioDTO> beneficiarios;
    const ResultadoDTO resultado = backend.beneficiarios().listar(beneficiarios);
    if (!resultado.exito) {
        pagina->setBeneficiarios({});
        if (ventana) ventana->mostrarMensaje(textoLocal(resultado.mensaje), true);
        return;
    }

    QVector<BeneficiarioFila> filas;
    const std::string tipo = pagina->tipoSeleccionado().toLocal8Bit().toStdString();
    for (const BeneficiarioDTO& beneficiario : beneficiarios) {
        if (beneficiario.tipoBeneficiario != tipo) continue;

        bool idValido = false;
        const int id = textoLocal(beneficiario.idBeneficiario).toInt(&idValido);
        if (!idValido || id <= 0) {
            pagina->setBeneficiarios({});
            if (ventana)
                ventana->mostrarMensaje("La base de datos devolvió un beneficiario con un id no válido.", true);
            return;
        }

        BeneficiarioFila fila;
        fila.idBeneficiario = id;
        fila.identificador = textoLocal(beneficiario.identificadorInstitucional);
        fila.nombre = textoLocal(beneficiario.nombre + " " + beneficiario.apellido).trimmed();
        fila.correo = textoLocal(beneficiario.correo);
        fila.activo = beneficiario.estado == "Activo";
        filas.append(fila);
    }

    pagina->setBeneficiarios(filas);
}

}  // namespace

AltasBajasPresenter::AltasBajasPresenter(Aplicacion& backend, BaseWindow* ventana, AltasBajasPage* pagina)
    : PresenterBase(backend, ventana), pagina(pagina) {
}

void AltasBajasPresenter::enlazarSenales() {
    if (!pagina) return;
    Aplicacion* appBackend = &backend;
    BaseWindow* win = ventana;
    AltasBajasPage* pag = pagina;

    QObject::connect(pagina, &AltasBajasPage::tipoCambiado, pagina,
                     [appBackend, win, pag](const QString&) {
        cargarBeneficiarios(*appBackend, win, pag);
    });

    QObject::connect(pagina, &AltasBajasPage::cambiarEstadoRequested, pagina,
                     [appBackend, win, pag](const QString& identificador, bool activar) {
        const std::string id = identificador.toLocal8Bit().toStdString();
        const ResultadoDTO resultado = activar
            ? appBackend->beneficiarios().reactivar(id)
            : appBackend->beneficiarios().darDeBaja(id);
        if (win) win->mostrarMensaje(textoLocal(resultado.mensaje), !resultado.exito);
        if (resultado.exito) cargarBeneficiarios(*appBackend, win, pag);
    });
}

void AltasBajasPresenter::cargar() {
    cargarBeneficiarios(backend, ventana, pagina);
}

void conectarAltasBajas(Aplicacion& backend, BaseWindow* ventana, AltasBajasPage* pagina) {
    AltasBajasPresenter presenter(backend, ventana, pagina);
    presenter.conectar();
}
