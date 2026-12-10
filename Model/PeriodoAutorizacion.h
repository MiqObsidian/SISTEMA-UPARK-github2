#ifndef MODELO_PERIODO_AUTORIZACION_H
#define MODELO_PERIODO_AUTORIZACION_H

#include <string>

namespace modelo {

// Encapsulamiento
class PeriodoAutorizacion {
private:
    std::string etiqueta;
    std::string inicio;
    std::string fin;

    // Clase amiga
    friend class ModelHydrator;

    PeriodoAutorizacion(const std::string& etiqueta, const std::string& inicio, const std::string& fin);

public:
    PeriodoAutorizacion() = default;

    static bool crear(const std::string& etiqueta, const std::string& inicio,
                      const std::string& fin, PeriodoAutorizacion& out, std::string& error);

    // Getters
    const std::string& getEtiqueta() const { return etiqueta; }
    const std::string& getInicio() const { return inicio; }
    const std::string& getFin() const { return fin; }

    bool vigenteEn(const std::string& fechaIso) const;
    bool validar(std::string& error) const;
};

}  // namespace modelo

#endif
