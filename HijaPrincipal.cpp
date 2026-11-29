#include "HijaPrincipal.h"
#include "HijaPanelVentas.h" 
#include "HijaPanelStock.h" 
#include <wx/sizer.h>
#include "HijaPerfilDialog.h"
#include "HijaPanelEmpleados.h"
#include "HijaPanelCuentaCorriente.h"
#include <wx/notebook.h>

HijaPrincipal::HijaPrincipal(wxWindow* parent, GestorStock* stock, GestorVentas* ventas,GestorUsuario* usuarios, GestorMovimiento* mov):VentanaPrincipal(parent), 
	m_stock(stock),      
	m_ventas(ventas),     
	m_usuarios(usuarios),
	m_movimientos(mov)
{
	// crea cada una de las pestañas pasándoles únicamente los gestores que necesitan
	HijaPanelVentas* panelVentas = new HijaPanelVentas(m_panelmuestra, m_ventas, m_stock, m_usuarios, m_movimientos);
	HijaPanelStock* panelStock= new HijaPanelStock(m_panelmuestra, m_stock, m_movimientos);
	HijaPanelEmpleados* PanelEmpleados= new HijaPanelEmpleados(m_panelmuestra, m_usuarios);
	HijaPanelCuentaCorriente* panelCC = new HijaPanelCuentaCorriente(m_panelmuestra);
	
	m_panelmuestra->AddPage(panelVentas, "Gestión de Ventas", true);
	m_panelmuestra->AddPage(panelStock, "Gestión de Stock", false);
	m_panelmuestra->AddPage(PanelEmpleados, "Lista de Empleados",false);
	m_panelmuestra->AddPage(panelCC, "Cuenta Corriente", false);
	
	
}

void HijaPrincipal::BotonPerfil(wxCommandEvent& event)
{
	HijaPerfilDialog* dlg = new HijaPerfilDialog(this, m_usuarios);
	
	if(dlg->ShowModal()==1) {
		for (size_t i = 0; i < m_panelmuestra->GetPageCount(); i++){
			auto panel = m_panelmuestra->GetPage(i);
			
			auto panelEmpleados = dynamic_cast<HijaPanelEmpleados*>(panel);
			
			if (panelEmpleados){
				panelEmpleados->CargarGrilla();
				break;
			}
		}
	}
	dlg->Destroy();
}

