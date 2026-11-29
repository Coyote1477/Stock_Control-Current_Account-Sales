#ifndef HIJAPANELEMPLEADOS_H
#define HIJAPANELEMPLEADOS_H

#include "wxfb_project.h"
#include "GestorUsuarios.h"

class HijaPanelEmpleados : public PanelEmpleados {
private:
	GestorUsuario* m_usuarios;
	
public:
	HijaPanelEmpleados(wxWindow* parent, GestorUsuario* usuarios);
	
	void CargarGrilla();
	
protected:
	void OnEliminar(wxCommandEvent& event) override;
};

#endif
