#ifndef MODELO_ADMIN_H
#define MODELO_ADMIN_H

#include <string>
#include "CuentaPersonal.h"

namespace modelo {

// Herencia
class Admin : public CuentaPersonal {
private:
    std::string nivelAcceso;

    // Clase amiga
    friend class ModelHydrator;

public:
    Admin(const std::string& usuario, const std::string& nombre, const std::string& apellido,
          const std::string& correo, const std::string& telefono, const std::string& nivelAcceso);

    // Getters
    const std::string& getNivelAcceso() const { return nivelAcceso; }

    // Setters
    bool setNivelAcceso(const std::string& nivel, std::string& error);

    // Polimorfismo
    std::string tipoEntidad() const override { return "Admin"; }
    std::string rol() const override { return "Admin"; }
    std::string describirPermisos() const override {
        return "Puede administrar beneficiarios, cajones, historial e incidencias.";
    }
    bool puede(Accion accion) const override;
};

}  // namespace modelo

#endif
