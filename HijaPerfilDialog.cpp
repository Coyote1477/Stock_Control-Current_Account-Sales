#include "HijaPerfilDialog.h"
#include <wx/msgdlg.h>
#include "Funciones.h"
using namespace std;

HijaPerfilDialog::HijaPerfilDialog(wxWindow* parent, GestorUsuario* usuarios)
	: PerfilDialog(parent), m_usuarios(usuarios)
{
}


void HijaPerfilDialog::OnGuardar(wxCommandEvent& event){
	int pos=m_usuarios->GetIdAct();
	Usuario u=m_usuarios->consultarDatos(pos);
	
	wxString telStr = m_nuevoTel->GetValue();
	wxString contraStr = m_nuevaContra->GetValue();
	wxString emailStr = m_nuevoCorreo->GetValue();
	
	if (!telStr.IsEmpty()) {
		u.telefono = stod(telStr.ToStdString()); 
	}
	
	if (!contraStr.IsEmpty()) {
		u.contrasenia = stoi(contraStr.ToStdString()); 
	}
	
	if (!emailStr.IsEmpty()) {
		strcpy(u.email, emailStr.ToStdString().c_str());
	}
	
	string errores=ValidarUsuario(u);
	if(!errores.empty()) {
		wxMessageBox(errores, "error",wxOK);
	}else {
		if (!telStr.IsEmpty()) {
			m_usuarios->editarPerfil<double>(u.telefono, 't');
		}
		
		if (!contraStr.IsEmpty()) {
			m_usuarios->editarPerfil<int>(u.contrasenia, 'c');
		}
		
		if (!emailStr.IsEmpty()) {
			m_usuarios->editarPerfil<string>(u.email, 'e');
		}
		wxMessageBox("Datos modificados con éxito.", "Confirmación", wxOK);
		EndModal(1);
	}
}

void HijaPerfilDialog::OnCancelar(wxCommandEvent& event)
{
	EndModal(0);
}
