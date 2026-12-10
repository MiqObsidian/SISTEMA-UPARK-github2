#pragma once

#include <QMap>
#include <QString>
#include <memory>
#include <vector>

#include "PresenterBase.h"
#include "DTO/CajonDTO.h"

class ZonasPage;

class MapaPresenter : public PresenterBase {
private:
    ZonasPage* pagina = nullptr;
    bool permiteEditar = false;
    std::shared_ptr<QMap<QString, std::vector<CajonDTO>>> cajonesPorZona;
    std::shared_ptr<QMap<QString, int>> capacidadesPorZona;

protected:
    void enlazarSenales() override;
    void cargar() override;

public:
    MapaPresenter(Aplicacion& backend, BaseWindow* ventana, ZonasPage* pagina, bool permiteEditar);
    std::string nombre() const override { return "MapaPresenter"; }
};

void conectarMapa(Aplicacion& backend, BaseWindow* ventana, ZonasPage* pagina,
                  bool permiteEditar);
