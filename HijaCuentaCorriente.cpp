#include "HijaCuentaCorriente.h"
#include <wx/msgdlg.h>

HijaCuentaCorriente::HijaCuentaCorriente(wxWindow* parent) 
	: CuentaCorrienteDialog(parent) 
{
	m_dateVencimiento->SetValue(wxDateTime::Today());
}

void HijaCuentaCorriente::OnAceptar(wxCommandEvent& event) {
	// asegurar que hay datos
	if (m_txtCliente->IsEmpty() || m_txtCuit->IsEmpty()) {
		wxMessageBox("Por favor complete Cliente y DNI.", "Faltan datos"); 
		return;
	}
	EndModal(wxID_OK);
}

int HijaCuentaCorriente::GetCuitInt(){
	long cuit = 0;
	m_txtCuit->GetValue().ToLong(&cuit);
	return (int)cuit;
}

wxString HijaCuentaCorriente::GetCliente() { return m_txtCliente->GetValue(); }
wxString HijaCuentaCorriente::GetCuit() { return m_txtCuit->GetValue(); }
wxString HijaCuentaCorriente::GetCondicion() { return m_txtCondicion->GetValue(); }

// conversion de fecha
int HijaCuentaCorriente::GetFechaVencNum(){
	wxDateTime dt = m_dateVencimiento->GetValue();
	return (dt.GetYear() * 10000) + ((dt.GetMonth() + 1) * 100) + dt.GetDay();
}

wxString HijaCuentaCorriente::GetFechaVencimiento() {
	return m_dateVencimiento->GetValue().FormatISODate();
}
