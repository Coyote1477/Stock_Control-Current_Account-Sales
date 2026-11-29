#ifndef HIJAMODENTIDAD_H
#define HIJAMODENTIDAD_H

#include "wxfb_project.h"
#include "GestorEntidades.h"

class HijaModEntidad : public ModificarEntidadDialog {
	
private:
	Entidad m_entidad;  
	
protected:
	void onAceptar( wxCommandEvent& event ) override;
	
public:
	HijaModEntidad(wxWindow* parent, const Entidad& e);
	~HijaModEntidad();
	
	Entidad GetEntidadModificada() const;
};

#endif
