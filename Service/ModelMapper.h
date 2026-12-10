#ifndef SERVICE_MODEL_MAPPER_H
#define SERVICE_MODEL_MAPPER_H

#include <string>

#include "../DTO/BeneficiarioDTO.h"
#include "../DTO/CajonDTO.h"
#include "../DTO/IncidenciaDTO.h"
#include "../DTO/VehiculoDTO.h"
#include "../Model/Beneficiario.h"
#include "../Model/Cajon.h"
#include "../Model/Enums.h"
#include "../Model/Incidencia.h"
#include "../Model/Vehiculo.h"

namespace mapper {

// Polimorfismo
inline BeneficiarioDTO aDTO(const modelo::Beneficiario& b) {
    BeneficiarioDTO d;
    d.idBeneficiario = std::to_string(b.getId());
    d.estado = modelo::aTexto(b.getEstado());
    d.fechaCreacion = b.getFechaCreacion();
    d.correo = b.getCorreo();
    d.telefono = b.getTelefono();
    d.nombre = b.getNombre();
    d.apellido = b.getApellido();
    d.periodoAutorizacion = b.getPeriodo().getEtiqueta();
    d.periodoInicio = b.getPeriodo().getInicio();
    d.periodoFin = b.getPeriodo().getFin();
    d.cajonAsignado = std::to_string(b.getNumCajon());
    d.areaEstacionamiento = b.getZona();
    d.tipoBeneficiario = b.tipoBeneficiario();
    d.identificadorInstitucional = b.identificadorInstitucional();
    return d;
}

inline VehiculoDTO aDTO(const modelo::Vehiculo& v) {
    VehiculoDTO d;
    d.idVehiculo = std::to_string(v.getId());
    d.placa = v.getPlaca();
    d.marca = v.getMarca();
    d.modelo = v.getModelo();
    d.idBeneficiario = std::to_string(v.getIdPropietario());
    d.color = v.getColor();
    d.tipo = v.getTipo();
    return d;
}

inline CajonDTO aDTO(const modelo::Cajon& c) {
    CajonDTO d;
    d.idCajon = std::to_string(c.getId());
    d.numCajon = std::to_string(c.getNumCajon());
    d.estado = modelo::aTexto(c.getEstado());
    d.zona = c.getZona();
    d.seccion = c.getSeccion();
    d.fila = c.getFila();
    d.tipoVehiculo = c.getTipoVehiculoActual();
    d.fabricanteVehiculo = c.getMarcaVehiculoActual();
    d.modeloVehiculo = c.getModeloVehiculoActual();
    d.placaVehiculo = c.getPlacaVehiculoActual();
    d.nombreBeneficiario = c.getNombreBeneficiarioAsignado();
    d.identificadorBeneficiario = c.getIdentificadorBeneficiarioAsignado();
    d.vehiculosRegistrados = c.getVehiculosRegistradosDetalle();
    return d;
}

inline IncidenciaDTO aDTO(const modelo::Incidencia& inc) {
    IncidenciaDTO d;
    d.idIncidencia = std::to_string(inc.getId());
    d.tipoIncidencia = inc.getTipoIncidencia();
    d.descripcion = inc.getDescripcion();
    d.estado = modelo::aTexto(inc.getEstado());
    d.fechaCreacion = inc.getFechaCreacion();
    d.idRegistro = std::to_string(inc.getIdRegistro());
    d.idOperador = std::to_string(inc.getIdOperador());
    return d;
}

}  // namespace mapper

#endif
