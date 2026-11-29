#ifndef HIJAAGREGARPAGO_H
#define HIJAAGREGARPAGO_H

#include "wxfb_project.h"
#include "GestorMovimientosCC.h"
#include <string>

class HijaAgregarPago : public AgregarPagoDialog {
protected:
	void OnCancelar( wxCommandEvent& event )  override;

public:
	HijaAgregarPago(wxWindow* parent);
	
	void SetContext(int entidadId, bool esCliente);
	
private:
	int  m_entidadId = -1;
	bool m_esCliente = true;
	
private:
	void OnAceptar(wxCommandEvent& event);   
};

#endif
