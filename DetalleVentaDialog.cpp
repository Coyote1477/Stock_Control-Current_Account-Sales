#include "DetalleVentaDialog.h"
#include <wx/msgdlg.h>
#include <wx/string.h>
#include <vector>
#include <iomanip>

using namespace std;

// el método de pago se guarda como un número entero, la función convierte el número wn texto
static string ObtenerTextoPago(Ventas& v) {
	int p = v.MetodoPago();
	if (p == 8 || p == 9) {
		string detalle = v.DetallePago();
		if (!detalle.empty()) return detalle;
	}
	switch(p) {
	case 0: return "Efectivo";       
	case 1: return "Transferencia";  
	case 2: return "Debito";
	case 3: return "Credito 1P";
	case 4: return "Credito 3P";
	case 5: return "Credito 6P";
	case 6: return "Credito 12P";
	case 7: return "Cheque"; 
	case 8: return "Cuenta Corriente";
	case 9: return "Otros";
	default: return "Otros";          
	}
}

DetalleVentaDialog::DetalleVentaDialog(wxWindow* parent, int idVenta, GestorVentas* ventas, GestorStock* stock, GestorUsuario* usuarios)
	: DetalleVentaBase(parent)
{
	m_idVenta = idVenta;
	m_ventas = ventas;
	m_stock = stock;
	m_usuarios = usuarios;
	
	// vincula el botón de cerrar
	if (m_btnCerrar) {
		m_btnCerrar->Bind(wxEVT_BUTTON, &DetalleVentaDialog::OnBotonCerrar, this);
	}
	
	CargarDatos();
}

void DetalleVentaDialog::CargarDatos() {
	//filtra solo los renglones que coincidan con el ID de esta venta
	vector<Ventas> lista = m_ventas->listarVentas();
	vector<Ventas> ticketActual;
	
	for (unsigned int i = 0; i < lista.size(); i++) {
		if (lista[i].GetIdVenta() == m_idVenta) {
			ticketActual.push_back(lista[i]);
		}
	}
	
	// si por algún error no hay datos avisa
	if (ticketActual.empty()) {
		wxMessageBox("No se encontraron detalles para esta venta.", "Error");
		return;
	}
	
	Ventas primera = ticketActual[0];
	
	if (m_lblNumVenta) m_lblNumVenta->SetLabel("N° de Venta: " + to_string(m_idVenta));
	
	//arregla fecha
	long f = primera.Fecha();
	int d = f%100; int m = (f/100)%100; int a = f/10000;
	if (m_lblFecha && m > 0) {
		wxDateTime fV(d, (wxDateTime::Month)(m-1), a);
		m_lblFecha->SetLabel("Fecha: " + fV.Format("%d/%m/%Y"));
	}
	
	// nombre del vendedor que hizo la venta
	Usuario u = m_usuarios->consultarDatos(primera.GetIdEmpleado());
	if (m_lblVendedor) m_lblVendedor->SetLabel("Vendedor: " + string(u.apellido) + " " + string(u.nombre));
	
	if (m_lblPago) m_lblPago->SetLabel("Método de Pago: " + ObtenerTextoPago(primera));
	
	
	if (m_gridDetalle) {
		if (m_gridDetalle->GetNumberRows() > 0) m_gridDetalle->DeleteRows(0, m_gridDetalle->GetNumberRows());
		
		double subtotalBruto = 0;
		double costoTotal = 0;
		
		// recorre los artículo comprados en la venta
		for (unsigned int i = 0; i < ticketActual.size(); i++) {
			int fila = m_gridDetalle->GetNumberRows();
			m_gridDetalle->AppendRows(1);
			
			int codProd = ticketActual[i].VerCodProducto();
			
			// consulta detalles al gestor
			int idxP = m_stock->BuscarPorCodigo(codProd);
			int cant = ticketActual[i].Cantidad();
			
			//calculo para precio bruto sin descuento/aumento
			float porcentaje = ticketActual[i].PorcentajeAjuste();
			double factor = 1.0 + (porcentaje / 100.0);
			double precioUnitarioBruto = (ticketActual[i].PrecioVenta() / cant) / factor;
			
			double subtotalRenglon = precioUnitarioBruto * cant;
			
			m_gridDetalle->SetCellValue(fila, 0, to_string(codProd));
			
			//descripcion detallada del producto
			if (idxP != -1) {
				Producto p = m_stock->MostrarItem(idxP).GetProd();
				string desc = string(p.VerModelo()) + " " + string(p.VerColor());
				
				if (p.VerTalle() != "0" && !p.VerTalle().empty()) {
					desc += " (Talle " + p.VerTalle() + ")";
				}
				
				m_gridDetalle->SetCellValue(fila, 1, desc);
				costoTotal += (p.VerCosto() * cant); 
			}
			
			m_gridDetalle->SetCellValue(fila, 2, wxString::Format("$ %.2f", precioUnitarioBruto));
			m_gridDetalle->SetCellValue(fila, 3, to_string(cant));
			m_gridDetalle->SetCellValue(fila, 4, wxString::Format("$ %.2f", subtotalRenglon));
			
			subtotalBruto += subtotalRenglon;
		}
		
		m_gridDetalle->AutoSizeColumns();
		
		// calculos financieros
		float porcentajeAplicado = primera.PorcentajeAjuste(); 
		double montoAjuste = subtotalBruto * (porcentajeAplicado / 100.0);
		double totalFinal = subtotalBruto + montoAjuste; // lo que pagaron
		double gananciaNeta = totalFinal - costoTotal;   
		
		if (m_subt) m_subt->SetLabel("Subtotal: $ " + wxString::Format("%.2f", subtotalBruto));
		
		if (m_descau) {
			string textoAjuste = "Descuento/Aumento aplicado: ";
			if (porcentajeAplicado < 0) textoAjuste += "Desc. " + wxString::Format("%.2f", -porcentajeAplicado) + "% (-$ " + wxString::Format("%.2f", -montoAjuste) + ")";
			else if (porcentajeAplicado > 0) textoAjuste += "Aum. " + wxString::Format("%.2f", porcentajeAplicado) + "% (+$ " + wxString::Format("%.2f", montoAjuste) + ")";
			else textoAjuste += "Ninguno";
			m_descau->SetLabel(textoAjuste);
		}
		
		if (m_totaal) m_totaal->SetLabel("Total Final: $ " + wxString::Format("%.2f", totalFinal));
		if (m_ganancia) m_ganancia->SetLabel("Ganancia Neta: $ " + wxString::Format("%.2f", gananciaNeta));
	}
}

void DetalleVentaDialog::OnBotonCerrar(wxCommandEvent& event) {
	EndModal(wxID_OK);
}


