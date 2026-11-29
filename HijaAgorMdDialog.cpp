#include "HijaAgorMdDialog.h"
#include "Producto.h"
#include "string_conv.h"
#include "Funciones.h"
#include <wx/msgdlg.h>
#include <ctime>
#include "GestorEntidades.h"
#include "GestorMovimientosCC.h"
#include <wx/valtext.h>

using namespace std;

// prepara la ventana dependiendo lo que el usuario quiera hacer (agregar o modificar item)
HijaAgorMdDialog::HijaAgorMdDialog(wxWindow *parent, GestorStock *stock, GestorMovimiento *mov, ModoDialogo modo, Item it) 
	: AgorMdDialog(parent), m_stock(stock), m_movimientos(mov), m_modo(modo), m_item(it) {
	
	// bloquea las cajas de texto para que el usuario escriba solo números
	m_cod->SetValidator(wxTextValidator(wxFILTER_DIGITS));
	m_precio->SetValidator(wxTextValidator(wxFILTER_DIGITS));
	m_costo->SetValidator(wxTextValidator(wxFILTER_DIGITS));
	m_cant->SetValidator(wxTextValidator(wxFILTER_DIGITS));
	m_stockmin->SetValidator(wxTextValidator(wxFILTER_DIGITS));
	m_stockmax->SetValidator(wxTextValidator(wxFILTER_DIGITS));
	m_cuilProv->SetValidator(wxTextValidator(wxFILTER_DIGITS));
	
	if(m_modo==ModoDialogo::AGREGAR) {
		SetTitle("Agregar Producto");
	}else {
		// si la ventana se abre para modificar, pre-carga todos los datos del producto
		SetTitle("Modificar Producto");
		
		Producto p=m_item.GetProd();
		
		m_proveedor->SetValue(m_item.VerProveedor());
		
		GestorEntidades gestorProv("Proveedores.dat");
		int id = gestorProv.buscarIdPorNombre(m_item.VerProveedor());
		if(id != -1){
			Entidad e = gestorProv.obtener(id);
			m_cuilProv->SetValue(wxString::Format("%d", e.cuil));
		}
		m_cuilProv->Enable(false); // Bloquea el DNI porque ya es un proveedor conocido
		
		// vuelca las variables del objeto a la interfaz gráfica
		m_cod->SetValue(std::to_string(p.VerCodigo()));
		m_tipo->SetValue(p.VerTipo());
		m_mod->SetValue(p.VerModelo());
		m_color->SetValue(p.VerColor());
		m_precio->SetValue(std::to_string(p.VerPrecio()));
		m_costo->SetValue(std::to_string(p.VerCosto()));
		m_talle->SetValue(p.VerTalle());
		m_cant->SetValue(std::to_string(m_item.VerCant()));
		m_stockmin->SetValue(to_string(m_item.VerStockMin()));
		m_stockmax->SetValue(to_string(m_item.VerStockMax()));
		
		// dpendiendo del botón se apreto, se bloquean algunas partes
		if (m_modo == ModoDialogo::MODIFICAR_GENERAL) {
			HabilitarCamposBase(true);
			
			m_color->Enable(false);
			m_talle->Enable(false);
			m_cant->Enable(false);
			m_cod->Enable(false);
		} else if (m_modo == ModoDialogo::MODIFICAR_VARIANTE) {
			HabilitarCamposBase(false);
			
			m_color->Enable(true);
			m_talle->Enable(true);
			m_cant->Enable(true);
			m_cod->Enable(true);
		} else if(m_modo == ModoDialogo::MODIFICAR_TODO){ 
			HabilitarCamposBase(true);
			m_color->Enable(true);
			m_talle->Enable(true);
			m_cant->Enable(true);
			m_cod->Enable(true);
		}
	}
}

void HijaAgorMdDialog::ClickAceptar( wxCommandEvent& event )  {
	// extracción y conversión de datos de las cajas de texto
	long cod,p,costo, cant, stock_min, stock_max;
	string proveedor = AMin(wx_to_std(m_proveedor->GetValue()));
	m_cod->GetValue().ToLong(&cod);
	string tipo = AMin(wx_to_std(m_tipo->GetValue()));
	string m = AMin(wx_to_std(m_mod->GetValue()));
	string co = AMin(wx_to_std(m_color->GetValue()));
	m_precio->GetValue().ToLong(&p);
	m_costo->GetValue().ToLong(&costo);
	string t=wx_to_std(m_talle->GetValue());
	m_cant->GetValue().ToLong(&cant);
	m_stockmin->GetValue().ToLong(&stock_min);
	m_stockmax->GetValue().ToLong(&stock_max);
	if(t.empty()) { t="Ninguno"; }
	
	Producto k(cod,tipo,m,co,p,costo,t);
	Item nuevo(proveedor, k, cant, stock_min, stock_max);
	
	string errProd= ValidarProducto(k);
	if(!errProd.empty()) {
		wxMessageBox(errProd, "Error", wxOK | wxICON_ERROR);
		return;
	}
	
	long fechaNumero;
	time_t tiempo = time(NULL);
	tm* now = localtime(&tiempo);
	
	fechaNumero = (now->tm_year + 1900) * 10000
		+ (now->tm_mon + 1) * 100
		+ now->tm_mday;
	
	string errores= ValidarItem(nuevo);
	long cantAnterior=m_item.VerCant();
	if(!errores.empty()) {
		wxMessageBox(errores, "error",wxOK | wxICON_ERROR);
		return; 
	}
	
	string aviso;
	if(m_modo==ModoDialogo::AGREGAR) {
		aviso=m_stock->AgregarItem(nuevo);
		
		Movimiento mov(nuevo.GetProd().VerCodigo(),
					   nuevo.GetProd().VerColor(),
					   nuevo.GetProd().VerTalle(),
					   "STOCK_INICIAL",
					   nuevo.VerCant(),
					   fechaNumero,
					   nuevo.GetProd().VerPrecio(),
					   nuevo.GetProd().VerCosto());
		m_movimientos->AgregarMovimiento(mov);
		
		long cuilLong = 0;
		if (!m_cuilProv->GetValue().ToLong(&cuilLong) || cuilLong <= 0) {
			wxMessageBox("DNI de proveedor invalido.", "Error", wxOK | wxICON_ERROR);
			return;
		}
		int cuilProv = (int)cuilLong;
		
		string nombreProv = wx_to_std(m_proveedor->GetValue());
		
		GestorEntidades gestorProv("Proveedores.dat");
		
		// si el proveedor es nuevo, lo da de alta automáticamente
		int idProv = gestorProv.buscarIdPorCuil(cuilProv);
		if (idProv == -1) {
			idProv = gestorProv.asignarNuevoId();
			gestorProv.agregar(idProv, cuilProv, 0, 0, nombreProv);
		}
		
		int importe = (int)(costo * cant);
		
		string detalle = "Compra: " + m;
		if (detalle.size() > 49) detalle = detalle.substr(0, 49);
		
		// genera una deuda automática en la cuenta corriente del Proveedor
		GestorMovimientos movProv("MovProveedores.dat");
		movProv.agregar((int)fechaNumero, idProv, importe, 0, detalle);
		
	} else if (m_modo == ModoDialogo::MODIFICAR_GENERAL) {
		// modifica las variables estáticas y el proveedor de todo el lote de variantes
		m_stock->ModificarDatosBase(m_item.GetProd().VerCodigo(), tipo, m,
									p, costo, proveedor, stock_min, stock_max);
									{
										long cuilLong = 0;
										if (!m_cuilProv->GetValue().ToLong(&cuilLong) || cuilLong <= 0) {
											wxMessageBox("CUIL de proveedor inválido.", "Error", wxOK | wxICON_ERROR);
											return;
										}
										int cuilNuevo = (int)cuilLong;
										string nombreNuevo = wx_to_std(m_proveedor->GetValue());
										string nombreViejo = m_item.VerProveedor(); 
										
										GestorEntidades gestorProv("Proveedores.dat");
										
										// actualiza los datos del proveedor si el usuario modificó su nombre o DNI
										int idProv = gestorProv.buscarIdPorNombre(nombreViejo);
										
										if (idProv != -1) {
											Entidad e = gestorProv.obtener(idProv);
											memset(e.nombre, 0, sizeof(e.nombre));
											strncpy(e.nombre, nombreNuevo.c_str(), sizeof(e.nombre) - 1);
											e.cuil = cuilNuevo;
											gestorProv.actualizar(e);
										} else {
											int idPorCuil = gestorProv.buscarIdPorCuil(cuilNuevo);
											if (idPorCuil != -1) {
												Entidad e = gestorProv.obtener(idPorCuil);
												memset(e.nombre, 0, sizeof(e.nombre));
												strncpy(e.nombre, nombreNuevo.c_str(), sizeof(e.nombre) - 1);
												gestorProv.actualizar(e);
											} else {
												int nuevoId = gestorProv.asignarNuevoId();
												gestorProv.agregar(nuevoId, cuilNuevo, 0, 0, nombreNuevo);
											}
										}
									}
	}else if(m_modo == ModoDialogo::MODIFICAR_TODO) {
		// borra la base anterior y recrea el producto
		m_stock->EliminarPorCodigo(m_item.GetProd().VerCodigo());
		aviso = m_stock->AgregarItem(nuevo);
		long diferencia = nuevo.VerCant() - cantAnterior;
		if(diferencia != 0) {
			Movimiento mov(
						   nuevo.GetProd().VerCodigo(),
						   nuevo.GetProd().VerColor(),
						   nuevo.GetProd().VerTalle(),
						   "AJUSTE DE STOCK",
						   diferencia, 
						   fechaNumero,
						   nuevo.GetProd().VerPrecio(),
						   nuevo.GetProd().VerCosto()
						   );
			m_movimientos->AgregarMovimiento(mov);
		}
	}else if(m_modo == ModoDialogo::MODIFICAR_VARIANTE) {
		// modifica solo un color/talle particular
		m_stock->EliminarItem(m_item.GetProd().VerCodigo(), 
							  m_item.GetProd().VerColor(),
							  m_item.GetProd().VerTalle());
		aviso = m_stock->AgregarItem(nuevo);
		long diferencia = nuevo.VerCant() - cantAnterior;
		if(diferencia != 0) {
			Movimiento mov(nuevo.GetProd().VerCodigo(),
						   nuevo.GetProd().VerColor(),
						   nuevo.GetProd().VerTalle(),
						   "AJUSTE DE STOCK",
						   diferencia,
						   fechaNumero,
						   nuevo.GetProd().VerPrecio(),
						   nuevo.GetProd().VerCosto());
			m_movimientos->AgregarMovimiento(mov);
		}
	}
	if (!aviso.empty()) {
		wxMessageBox(aviso, "Advertencia de Stock", wxOK | wxICON_WARNING);
	}
	m_item=nuevo;
	EndModal(1); // cierra la ventana y devuelve 1 para que se recargue la grilla principal
}

// cierra la ventana devolviendo 0
void HijaAgorMdDialog::ClickCancelar( wxCommandEvent& event )  {
	EndModal(0);
}

Item HijaAgorMdDialog::GetNuevoItem() const {
	return m_item;
}

// cada vez que el usuario teclea algo en la caja del Código
void HijaAgorMdDialog::OnTextCod(wxCommandEvent& event){
	if(m_modo != ModoDialogo::AGREGAR) return;
	
	wxString codStr = m_cod->GetValue();
	
	if (codStr.IsEmpty()) {
		LimpiarCamposBase();
		HabilitarCamposBase(true);
		m_color->Enable(true);
		m_talle->Enable(true);
		return;
	}
	
	long codigo;
	if (!codStr.ToLong(&codigo)) {
		HabilitarCamposBase(true);
		return;
	}
	// busca si el código que el usuario está tipeando ya pertenece a un modelo existente
	int pos = m_stock->BuscarPorCodigo(codigo);
	
	if (pos >= 0) {
		Item it = m_stock->MostrarItem(pos);
		Producto p = it.GetProd();
		
		GestorEntidades gestorProv("Proveedores.dat");
		
		int id = gestorProv.buscarIdPorNombre(it.VerProveedor());
		
		// rellena automáticamente los datos
		m_tipo->SetValue(p.VerTipo());
		m_mod->SetValue(p.VerModelo());
		m_precio->SetValue(wxString::Format("%.2f", p.VerPrecio()));
		m_costo->SetValue(wxString::Format("%.2f", p.VerCosto()));
		m_proveedor->SetValue(it.VerProveedor());
		if(id!=-1) {
			Entidad e = gestorProv.obtener(id);
			m_cuilProv->SetValue(wxString::Format("%d", e.cuil));
		}
		m_stockmin->SetValue(wxString::Format("%d", it.VerStockMin()));
		m_stockmax->SetValue(wxString::Format("%d", it.VerStockMax()));
		
		HabilitarCamposBase(false);
		
		// se dejan libres solo los campos correspondientes a la variante
		m_color->Enable(true);
		cout << "Precio leido: " << p.VerPrecio() << endl;
		cout << "Costo leido: " << p.VerCosto() << endl;
	}
	else {
		// si el código es nuevo, le habilita todos los campos en blanco
		HabilitarCamposBase(true);
		m_color->Enable(true);
		m_talle->Enable(true);
	}
}

void HijaAgorMdDialog::HabilitarCamposBase(bool estado)
{
	m_tipo->Enable(estado);
	m_mod->Enable(estado);
	m_precio->Enable(estado);
	m_costo->Enable(estado);
	m_proveedor->Enable(estado);
	m_stockmin->Enable(estado);
	m_stockmax->Enable(estado);
}

void HijaAgorMdDialog::LimpiarCamposBase()
{
	m_tipo->Clear();
	m_mod->Clear();
	m_precio->Clear();
	m_costo->Clear();
	m_proveedor->Clear();
	m_cuilProv->Clear();
	m_stockmin->Clear();
	m_stockmax->Clear();
	
}

// se dispara cuando el usuario teclea en el nombre del Proveedor
void HijaAgorMdDialog::OnProveedorChanged( wxCommandEvent& event )  {
	string nombre = AMin(wx_to_std(m_proveedor->GetValue()));
	
	if(nombre.empty()){
		m_cuilProv->Clear();
		m_cuilProv->Enable(true);
		return;
	}
	
	GestorEntidades gestorProv("Proveedores.dat");
	
	// si el usuario escribe Nike y se reconoce el nombre
	int id = gestorProv.buscarIdPorNombre(nombre);
	
	if(id != -1){
		Entidad e = gestorProv.obtener(id);
		// llena automáticamente el DNI del proveedor
		m_cuilProv->SetValue(wxString::Format("%d", e.cuil));
		m_cuilProv->Enable(false);  // lo bloquea
	}
	else{
		// si es un proveedor nuevo, se habilita la caja del DNI para que lo cargue por primera vez
		m_cuilProv->Clear();
		m_cuilProv->Enable(true); 
	}
}
