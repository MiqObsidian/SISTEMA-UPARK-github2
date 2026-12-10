#pragma once

#include "PresenterBase.h"

class AltasBajasPage;

class AltasBajasPresenter : public PresenterBase {
private:
    AltasBajasPage* pagina = nullptr;

protected:
    void enlazarSenales() override;
    void cargar() override;

public:
    AltasBajasPresenter(Aplicacion& backend, BaseWindow* ventana, AltasBajasPage* pagina);
    std::string nombre() const override { return "AltasBajasPresenter"; }
};

void conectarAltasBajas(Aplicacion& backend, BaseWindow* ventana, AltasBajasPage* pagina);
