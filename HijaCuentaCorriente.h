#ifndef HIJACUENTACORRIENTE_H
#define HIJACUENTACORRIENTE_H

#include "wxfb_project.h" 

class HijaCuentaCorriente : public CuentaCorrienteDialog {
public:
	HijaCuentaCorriente(wxWindow* parent);
	
	wxString GetCliente();
	wxString GetCuit();
	wxString GetCondicion();
	wxString GetFechaVencimiento();
	
	int GetCuitInt();
	int GetFechaVencNum();
	
	void OnAceptar(wxCommandEvent& event);
};

#endif
