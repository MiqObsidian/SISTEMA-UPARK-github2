#ifndef REPOSITORY_BASE_H
#define REPOSITORY_BASE_H

#include <string>
#include "../Database/ConexionBD.h"

// Abstraccion
// Herencia
class RepositoryBase {
protected:
    ConexionBD& conexion;
    mutable std::string ultimoError;

    explicit RepositoryBase(ConexionBD& conexion) : conexion(conexion) {}

    bool verificarConexion() const {
        ultimoError.clear();
        if (!conexion.estaConectado()) {
            ultimoError = "No existe una conexion activa con la base de datos.";
            return false;
        }
        return true;
    }

public:
    virtual ~RepositoryBase() = default;

    // Polimorfismo
    virtual std::string nombreTabla() const = 0;

    // Getters
    std::string getUltimoError() const { return ultimoError; }
};

#endif
