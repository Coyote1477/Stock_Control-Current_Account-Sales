#include "HijaPanelEmpleados.h"
#include <wx/msgdlg.h>
using namespace std;

HijaPanelEmpleados::HijaPanelEmpleados(wxWindow* parent, GestorUsuario* usuarios)
	: PanelEmpleados(parent), m_usuarios(usuarios)
{
	m_grillavendedor->EnableEditing(false);
	CargarGrilla();
}

void HijaPanelEmpleados::CargarGrilla()
{
	// le pide al Gestor la lista de todos los usuarios activos
	vector<Usuario> lista = m_usuarios->listarUsuarios();
	
	m_grillavendedor->ClearGrid();
	
	// arranca de 0
	if (m_grillavendedor->GetNumberRows() > 0)
		m_grillavendedor->DeleteRows(0, m_grillavendedor->GetNumberRows());
	
	for (size_t i = 0; i < lista.size(); i++) {
		m_grillavendedor->AppendRows(1);
		
		m_grillavendedor->SetCellValue(i, 0, lista[i].nombre);
		m_grillavendedor->SetCellValue(i, 1, lista[i].apellido);
		m_grillavendedor->SetCellValue(i, 2, lista[i].email);
		m_grillavendedor->SetCellValue(i, 3, to_string((long long)lista[i].telefono));
	}
}

void HijaPanelEmpleados::OnEliminar(wxCommandEvent& event){
	int fila = m_grillavendedor->GetGridCursorRow();
	
	if (fila < 0) {
		wxMessageBox("Debe seleccionar un empleado.", "Error", wxOK | wxICON_ERROR);
		return;
	}
	
	string nombre = m_grillavendedor->GetCellValue(fila, 0).ToStdString();
	string apellido = m_grillavendedor->GetCellValue(fila, 1).ToStdString();
	
	int x= wxMessageBox("Estas seguro de eliminar este usuario?","Advertencia",wxYES_NO|wxICON_QUESTION);
	
	if(x==wxYES) {
		// el gestor borra el usuario
		m_usuarios->eliminar(nombre, apellido);
		wxMessageBox("Empleado eliminado.", "OK", wxOK | wxICON_INFORMATION);
	}
	
	CargarGrilla();
}
