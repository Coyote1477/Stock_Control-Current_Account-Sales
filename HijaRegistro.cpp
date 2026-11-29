#include "HijaRegistro.h"
#include <wx/msgdlg.h>
#include "Funciones.h"

HijaRegistro::HijaRegistro(wxWindow* parent, GestorUsuario* usuarios)
	: VentanaRegistro(parent), m_usuarios(usuarios)
{
}

void HijaRegistro::ClickAceptar(wxCommandEvent& event)
{
	wxString contraStr = m_textContra->GetValue();
	long contraLong;
	
	if (!contraStr.ToLong(&contraLong)) {
		wxMessageBox("Error: La contraseña es un PIN, por lo que debe ser numérica.", "Error de registro", wxOK | wxICON_ERROR);
		return; 
	}
	
	Usuario u;
	
	strcpy(u.nombre, m_textNombre->GetValue().ToStdString().c_str());
	strcpy(u.apellido, m_textApellido->GetValue().ToStdString().c_str());
	
	u.telefono = atof(m_textTelefono->GetValue().ToStdString().c_str());
	strcpy(u.email, m_textEmail->GetValue().ToStdString().c_str());
	
	u.contrasenia = static_cast<int>(contraLong); 
	
	u.borrado = false;
	u.ventasRealizadas = 0;
	
	string errores = ValidarUsuario(u);
	
	if(errores.empty()) {
		
		bool ok = m_usuarios->registrarUsuario(u);
		
		if(not ok){
			wxMessageBox("El usuario ya existe o no se pudo registrar.", "Error", wxOK | wxICON_ERROR);
			return;
		}
		EndModal(1);
	} else {
		wxMessageBox(errores, "error", wxOK);
	}
}

