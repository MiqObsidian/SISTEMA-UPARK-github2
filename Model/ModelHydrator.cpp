#include "ModelHydrator.h"

#include <utility>

namespace modelo {

void ModelHydrator::fijarId(Entidad& e, int id) {
    e.id = id;
}

void ModelHydrator::hidratarPerfil(CuentaPerfil& perfil, int id, EstadoCuenta estado,
                                   const std::string& fechaCreacion) {
    perfil.id = id;
    perfil.estado = estado;
    perfil.fechaCreacion = fechaCreacion;
}

void ModelHydrator::hidratarCuentaPersonal(CuentaPersonal& cuenta, const std::string& contrasenaHash) {
    cuenta.contrasenaHash = contrasenaHash;
}

PeriodoAutorizacion ModelHydrator::hidratarPeriodo(const std::string& etiqueta,
                                                   const std::string& inicio,
                                                   const std::string& fin) {
    return PeriodoAutorizacion(etiqueta, inicio, fin);
}

void ModelHydrator::hidratarBeneficiario(Beneficiario& ben, int idCajon,
                                         std::vector<Vehiculo> vehiculos) {
    ben.idCajon = idCajon;
    ben.vehiculos = std::move(vehiculos);
}

void ModelHydrator::hidratarVehiculo(Vehiculo& v, int id, int idPropietario) {
    v.id = id;
    v.idPropietario = idPropietario;
}

void ModelHydrator::hidratarCajon(Cajon& cajon, int id, EstadoCajon estado,
                                  const std::string& tipoVehiculo,
                                  const std::string& marcaVehiculo,
                                  const std::string& modeloVehiculo,
                                  const std::string& placaVehiculo,
                                  const std::string& nombreBeneficiario,
                                  const std::string& identificadorBeneficiario,
                                  const std::string& vehiculosRegistrados) {
    cajon.id = id;
    cajon.estado = estado;
    cajon.tipoVehiculoActual = tipoVehiculo;
    cajon.marcaVehiculoActual = marcaVehiculo;
    cajon.modeloVehiculoActual = modeloVehiculo;
    cajon.placaVehiculoActual = placaVehiculo;
    cajon.nombreBeneficiarioAsignado = nombreBeneficiario;
    cajon.identificadorBeneficiarioAsignado = identificadorBeneficiario;
    cajon.vehiculosRegistradosDetalle = vehiculosRegistrados;
}

void ModelHydrator::hidratarRegistro(Registro& reg, int id, int idVehiculo, int idBeneficiario,
                                     int idOperador, const std::string& fechaEntrada,
                                     const std::string& fechaSalida, bool solicitudSalida) {
    reg.id = id;
    reg.idVehiculo = idVehiculo;
    reg.idBeneficiario = idBeneficiario;
    reg.idOperador = idOperador;
    reg.fechaHoraEntrada = fechaEntrada;
    reg.fechaHoraSalida = fechaSalida;
    reg.solicitudSalida = solicitudSalida;
}

void ModelHydrator::hidratarIncidencia(Incidencia& inc, int id, EstadoIncidencia estado,
                                       const std::string& fechaCreacion) {
    inc.id = id;
    inc.estado = estado;
    inc.fechaCreacion = fechaCreacion;
}

}  // namespace modelo
