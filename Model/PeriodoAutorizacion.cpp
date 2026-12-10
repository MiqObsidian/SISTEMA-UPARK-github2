#include "PeriodoAutorizacion.h"
#include "Validacion.h"

namespace modelo {

using validacion::fechaValida;
using validacion::recortar;

PeriodoAutorizacion::PeriodoAutorizacion(const std::string& etiqueta,
                                         const std::string& inicio,
                                         const std::string& fin)
    : etiqueta(etiqueta), inicio(inicio), fin(fin) {
}

bool PeriodoAutorizacion::crear(const std::string& etiqueta, const std::string& inicio,
                                const std::string& fin, PeriodoAutorizacion& out,
                                std::string& error) {
    const std::string e = recortar(etiqueta);
    const std::string i = recortar(inicio);
    const std::string f = recortar(fin);

    if (e.empty() || e.size() > 15) {
        error = "El periodo es obligatorio (maximo 15 caracteres).";
        return false;
    }
    if (!fechaValida(i) || !fechaValida(f)) {
        error = "Las fechas del periodo deben tener el formato AAAA-MM-DD.";
        return false;
    }
    if (i > f) {
        error = "La fecha de inicio no puede ser posterior a la de fin.";
        return false;
    }

    out = PeriodoAutorizacion(e, i, f);
    return true;
}

bool PeriodoAutorizacion::vigenteEn(const std::string& fechaIso) const {
    if (!fechaValida(inicio) || !fechaValida(fin) || !fechaValida(fechaIso)) {
        return false;
    }
    return fechaIso >= inicio && fechaIso <= fin;
}

bool PeriodoAutorizacion::validar(std::string& error) const {
    PeriodoAutorizacion tmp;
    return crear(etiqueta, inicio, fin, tmp, error);
}

}  // namespace modelo
