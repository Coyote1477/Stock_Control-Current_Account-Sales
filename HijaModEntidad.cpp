#include "HijaModEntidad.h"
#include <wx/msgdlg.h>
#include <ctime>

HijaModEntidad::HijaModEntidad(wxWindow* parent, const Entidad& e)
	: ModificarEntidadDialog(parent), m_entidad(e)
{
	m_textCtrl32->SetValue(wxString::Format("%d", e.limCredito));   
	m_textCtrl321->SetValue(wxString::FromUTF8(e.nombre));     
	m_textCtrl322->SetValue(wxString::FromUTF8(e.condPago));        
}

void HijaModEntidad::onAceptar( wxCommandEvent& event )
{
	wxString nombre = m_textCtrl321->GetValue().Trim();
	if (nombre.IsEmpty()) {
		wxMessageBox("El nombre no puede estar vacio.", "Error", wxOK | wxICON_ERROR);
		return;
	}
	
	long limCredito = 0;
	if (!m_textCtrl32->GetValue().ToLong(&limCredito) || limCredito < 0) {
		wxMessageBox("El limite de pago debe ser un numero valido.", "Error", wxOK | wxICON_ERROR);
		return;
	}
	
	// extra la condicion de pago
	wxString condPagoStr = m_textCtrl322->GetValue().Trim();
	long diasPago = 0;
	condPagoStr.ToLong(&diasPago);
	
	int nuevoFmax = 0;
	if (diasPago > 0) {
		time_t tiempo = time(NULL);
		tm fechaTm = *localtime(&tiempo);
		
		fechaTm.tm_mday += (int)diasPago;
		
		mktime(&fechaTm); 
		
		nuevoFmax = (fechaTm.tm_year + 1900) * 10000
			+ (fechaTm.tm_mon + 1) * 100
			+ fechaTm.tm_mday;
	}
	
	m_entidad.limCredito = (int)limCredito;
	m_entidad.fmax       = nuevoFmax;
	
	memset(m_entidad.nombre, 0, sizeof(m_entidad.nombre));
	strncpy(m_entidad.nombre, nombre.ToUTF8(), sizeof(m_entidad.nombre) - 1);
	
	memset(m_entidad.condPago, 0, sizeof(m_entidad.condPago));
	strncpy(m_entidad.condPago, condPagoStr.ToUTF8(), sizeof(m_entidad.condPago) - 1);
	
	EndModal(wxID_OK);
}

Entidad HijaModEntidad::GetEntidadModificada() const {
	return m_entidad;
}

HijaModEntidad::~HijaModEntidad() {}
