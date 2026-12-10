#pragma once

#include "PresenterBase.h"

class HistorialPage;

class HistorialPresenter : public PresenterBase {
private:
    HistorialPage* pagina = nullptr;

protected:
    void enlazarSenales() override;
    void cargar() override;

public:
    HistorialPresenter(Aplicacion& backend, BaseWindow* ventana, HistorialPage* pagina);
    std::string nombre() const override { return "HistorialPresenter"; }
};

void conectarHistorial(Aplicacion& backend, HistorialPage* pagina);
