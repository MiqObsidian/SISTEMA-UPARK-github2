#include "Sesion.h"
#include "../Repository/CuentaFactory.h"

#include <utility>

using namespace std;

void Sesion::iniciar(std::unique_ptr<modelo::CuentaPersonal> nuevaCuenta) {
    cuenta = std::move(nuevaCuenta);
}

void Sesion::iniciar(const CuentaDTO& dto) {
    int id = 0;
    try {
        if (!dto.idCuenta.empty()) {
            id = stoi(dto.idCuenta);
        }
    } catch (...) {
        id = 0;
    }

    cuenta = CuentaFactory::crearDesdeBD(
        id, dto.rol, dto.usuario, "", dto.estado,
        dto.nombre, dto.apellido, dto.correo, dto.telefono,
        dto.nivelAcceso, dto.turno);
}

void Sesion::cerrar() {
    cuenta.reset();
}

bool Sesion::estaActiva() const {
    return cuenta != nullptr;
}

bool Sesion::esAdmin() const {
    return cuenta && cuenta->rol() == "Admin";
}

bool Sesion::esOperador() const {
    return cuenta && cuenta->rol() == "Operador";
}

bool Sesion::puede(modelo::Accion accion) const {
    return cuenta && cuenta->puede(accion);
}

int Sesion::getIdCuenta() const {
    return cuenta ? cuenta->getId() : 0;
}

string Sesion::getUsuario() const {
    return cuenta ? cuenta->getUsuario() : "";
}

string Sesion::getNombreCompleto() const {
    return cuenta ? cuenta->nombreCompleto() : " ";
}

string Sesion::getRol() const {
    return cuenta ? cuenta->rol() : "";
}
