#ifndef MODELO_HYDRATOR_H
#define MODELO_HYDRATOR_H

#include <string>
#include <vector>

#include "Beneficiario.h"
#include "Cajon.h"
#include "CuentaPerfil.h"
#include "CuentaPersonal.h"
#include "Entidad.h"
#include "Enums.h"
#include "Incidencia.h"
#include "PeriodoAutorizacion.h"
#include "Registro.h"
#include "Vehiculo.h"

namespace modelo {

// Clase amiga
class ModelHydrator {
public:
    static void fijarId(Entidad& e, int id);

    static void hidratarPerfil(CuentaPerfil& perfil, int id, EstadoCuenta estado,
                               const std::string& fechaCreacion);

    static void hidratarCuentaPersonal(CuentaPersonal& cuenta, const std::string& contrasenaHash);

    static PeriodoAutorizacion hidratarPeriodo(const std::string& etiqueta,
                                               const std::string& inicio,
                                               const std::string& fin);

    static void hidratarBeneficiario(Beneficiario& ben, int idCajon,
                                     std::vector<Vehiculo> vehiculos);

    static void hidratarVehiculo(Vehiculo& v, int id, int idPropietario);

    static void hidratarCajon(Cajon& cajon, int id, EstadoCajon estado,
                              const std::string& tipoVehiculo = "",
                              const std::string& marcaVehiculo = "",
                              const std::string& modeloVehiculo = "",
                              const std::string& placaVehiculo = "",
                              const std::string& nombreBeneficiario = "",
                              const std::string& identificadorBeneficiario = "",
                              const std::string& vehiculosRegistrados = "");

    static void hidratarRegistro(Registro& reg, int id, int idVehiculo, int idBeneficiario,
                                 int idOperador, const std::string& fechaEntrada,
                                 const std::string& fechaSalida, bool solicitudSalida);

    static void hidratarIncidencia(Incidencia& inc, int id, EstadoIncidencia estado,
                                   const std::string& fechaCreacion);
};

}  // namespace modelo

#endif
