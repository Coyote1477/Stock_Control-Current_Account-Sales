#include "HijaAgregarPago.h"
#include <wx/msgdlg.h>
#include <wx/datetime.h>
#include <wx/string.h>

HijaAgregarPago::HijaAgregarPago(wxWindow* parent)
	: AgregarPagoDialog(parent)
{
	wxDateTime ahora = wxDateTime::Now();
	wxString fechaStr = ahora.Format("%d/%m/%Y");
	
}

// para ver si es cliente o proveedor
void HijaAgregarPago::SetContext(int entidadId, bool esCliente){
	m_entidadId = entidadId;
	m_esCliente = esCliente;
}

// pocesa el pago 
void HijaAgregarPago::OnAceptar(wxCommandEvent& event)
{
	try{
		// validacion
		if(m_entidadId < 0){
			wxMessageBox("Entidad inválida.", "Error", wxICON_ERROR);
			return;
		}
		
		// convierte lo que el usuario escribió en la caja de texto a un número entero
		int aporte = wxAtoi(m_textCtrl34->GetValue());
		
		// evita ingresos en negativo o pagos de $0
		if(aporte <= 0){
			wxMessageBox("El aporte debe ser mayor a 0.", "Atención", wxICON_WARNING);
			return;
		}
		
		// captura la fecha actual y se transforma en entero AAAAMMDD
		wxDateTime ahora = wxDateTime::Now();
		int fecha = ahora.GetYear() * 10000 + (ahora.GetMonth() + 1) * 100 + ahora.GetDay();
		
		string archMovs = m_esCliente ? "MovClientes.dat" : "MovProveedores.dat";
		
		// instancia el gestor de movimientos pasándole el archivo
		GestorMovimientos gm(archMovs);   
		
		gm.agregar(fecha, m_entidadId, 0, aporte, "Pago");
		
		EndModal(wxID_OK);
	}
	catch(const exception& ex){
		wxMessageBox(ex.what(), "Error", wxICON_ERROR);
	}
}

void HijaAgregarPago::OnCancelar( wxCommandEvent& event )  {
	event.Skip();
}
