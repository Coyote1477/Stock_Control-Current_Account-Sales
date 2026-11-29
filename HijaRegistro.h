#ifndef HIJAREGISTRO_H
#define HIJAREGISTRO_H

#include "wxfb_project.h"
#include "GestorUsuarios.h"
#include "wxfb_project.h"

class HijaRegistro : public VentanaRegistro {
private:
	GestorUsuario* m_usuarios;
	
public:
	HijaRegistro(wxWindow* parent, GestorUsuario* usuarios);
	
protected:
	void ClickAceptar(wxCommandEvent& event) override;
};

#endif
