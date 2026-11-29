#ifndef HIJAPERFILDIALOG_H
#define HIJAPERFILDIALOG_H

#include "wxfb_project.h"
#include "GestorUsuarios.h"

class HijaPerfilDialog : public PerfilDialog {
private:
	GestorUsuario* m_usuarios;
	
public:
	HijaPerfilDialog(wxWindow* parent, GestorUsuario* usuarios);
	
protected:
	void OnGuardar(wxCommandEvent& event) override;
	void OnCancelar(wxCommandEvent& event) override;
};

#endif
