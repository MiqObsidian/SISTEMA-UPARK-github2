#ifndef CUENTA_REPOSITORY_H
#define CUENTA_REPOSITORY_H

#include <memory>
#include <string>

#include "RepositoryBase.h"
#include "../DTO/CuentaDTO.h"
#include "../Model/CuentaPersonal.h"

using std::string;

class CuentaRepository : public RepositoryBase {
public:
    // Constructor
    explicit CuentaRepository(ConexionBD& conexion);

    std::string nombreTabla() const override { return "CuentaPerfil"; }

    // Carga polimorfica de Model (Admin u Operador hidratado con ModelHydrator)
    std::unique_ptr<modelo::CuentaPersonal> cargarPorUsuario(const string& usuario);

    // Buscar una cuenta de Admin u Operador por su nombre de usuario
    bool buscarPorUsuario(const string& usuario, CuentaDTO& resultado);

    // Guardar un nuevo hash de contrasena
    bool actualizarContrasenaHash(int idCuenta, const string& nuevoHash);
};

#endif
