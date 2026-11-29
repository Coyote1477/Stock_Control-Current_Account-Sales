#include "GestorVentas.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <cstring> 
#include <ctime>

using namespace std;

// pasa de char a string
static string SafeString(char* str, int maxLen = 50) {
	if (!str) return ""; 
	char buffer[100]; 
	strncpy(buffer, str, maxLen); 
	buffer[maxLen] = '\0'; // Fuerza el cierre de la cadena siempre.
	return string(buffer);
}

GestorVentas::GestorVentas() {
	m_nombreArchivo = "ventas_v3.dat";
}

bool GestorVentas::registrarVenta(Ventas v){
	ofstream archi(m_nombreArchivo, ios::binary | ios::app);
	
	if (!archi.is_open()){
		return false; 
	}
	
	archi.write(reinterpret_cast<char*>(&v), sizeof(Ventas));
	
	archi.close();
	return true;
}

vector<Ventas> GestorVentas::listarVentas(){
	vector<Ventas> lista;
	ifstream archi(m_nombreArchivo, ios::binary); 
	
	if(!archi.is_open()){
		return lista; 
	}
	
	Ventas v;
	while(archi.read(reinterpret_cast<char*>(&v), sizeof(Ventas))){
		if(!v.Eliminado()){
			lista.push_back(v);
		}
	}
	archi.close();
	return lista;
}

string GestorVentas::generarBalance(GestorUsuario &u){
	ifstream archi(m_nombreArchivo, ios::binary);
	if(!archi.is_open())
		return "No se pudo abrir el archivo de ventas";
	
	Ventas v;
	float totalIngresos = 0;
	float totalCostos = 0;
	int pagosEfectivo = 0, pagosTransferencia = 0, pagosDebito = 0, pagosCredito = 0, pagosOtros = 0;
	int ticketsEmitidos = 0;
	int articulosVendidos = 0; 
	
	int ultimoIdEmpleado = 0;
	
	while(archi.read(reinterpret_cast<char*>(&v), sizeof(Ventas))){
		if (!v.Eliminado()) { 
			totalIngresos += v.PrecioVenta();
			totalCostos += (v.Costo() * v.Cantidad());
			
			ticketsEmitidos++; 
			articulosVendidos += v.Cantidad(); 
			
			ultimoIdEmpleado = v.GetIdEmpleado(); 
			
			int mp = v.MetodoPago();
			if (mp == 0) pagosEfectivo++;
			else if (mp == 1) pagosTransferencia++;
			else if (mp == 2) pagosDebito++;
			else if (mp >= 3 && mp <= 6) pagosCredito++;
			else pagosOtros++;
		}
	}
	archi.close();
	
	vector<Usuario> ventasUsuarios = u.listarUsuarios();
	
	stringstream reporte; 
	
	if (ticketsEmitidos == 0) {
		reporte << "No hay ventas registradas para mostrar." << endl;
		return reporte.str();
	}
	
	reporte << " BALANCE GENERAL " << endl;
	reporte << "Articulos Vendidos: \t" << articulosVendidos << endl;
	reporte << "Renglones Registrados:\t" << ticketsEmitidos << endl;
	reporte << "Total Ingresos: \t$ " << totalIngresos << endl;
	reporte << "Total Costos:    \t$ " << totalCostos << endl;
	reporte << "GANANCIA NETA:   \t$ " << (totalIngresos - totalCostos) << endl; // La magia financiera acá.
	reporte << endl;
	reporte << "Detalle de Pagos (Por Renglón):" << endl;
	reporte << " - Efectivo:       \t" << pagosEfectivo << endl;
	reporte << " - Transferencia: \t" << pagosTransferencia << endl;
	reporte << " - Débito:        \t" << pagosDebito << endl;
	reporte << " - Crédito:       \t" << pagosCredito << endl;
	reporte << " - Otros/CC/Cheque:\t" << pagosOtros << endl;
	reporte << endl;
	
	reporte << "Ventas por vendedor: " << endl;
	for(size_t i=0; i < ventasUsuarios.size(); ++i) {
		reporte << SafeString(ventasUsuarios[i].nombre) << " " << SafeString(ventasUsuarios[i].apellido) 
			<< ": " << ventasUsuarios[i].ventasRealizadas << endl;	
	}
	
	return reporte.str(); 
}


bool GestorVentas::cancelarVenta(int id_venta, GestorStock &g, GestorUsuario &u, GestorMovimiento &m){
	ifstream archivolectura(m_nombreArchivo, ios::binary);
	if (!archivolectura.is_open()) return false;
	
	vector<Ventas> todasLasVentas;
	Ventas v;
	bool encontrado = false;
	
	while(archivolectura.read(reinterpret_cast<char*>(&v), sizeof(Ventas))){
		if (v.GetIdVenta() == id_venta && !v.Eliminado()){
			v.Eliminado(true);
			encontrado = true;
			
			string color = v.VerColorProducto();
			string talle = v.VerTalleProducto();
			
			// consulta al gedtor de stock dónde está este producto
			int idxStock = g.BuscarItem(v.VerCodProducto(), color, talle);
			
			if (idxStock != -1) {
				Item itemRecuperado = g.MostrarItem(idxStock);
				Producto prod= itemRecuperado.GetProd();
				string color = prod.VerColor();
				string talle = prod.VerTalle();
				
				// devuelve el stock
				for(int k=0; k < v.Cantidad(); k++){
					g.Cancelado(v.VerCodProducto(), color, talle);
				}
				
				time_t t = time(NULL);
				tm* now = localtime(&t);
				
				// formatea la fecha
				long fechaNumero = (now->tm_year + 1900) * 10000
					+ (now->tm_mon + 1) * 100
					+ now->tm_mday;
				
				// genera comprobante de cancelacion o devolucion
				Movimiento mov(
							   prod.VerCodigo(),
							   color,
							   talle,
							   "CANCELACION/DEVOLUCION",
							   v.Cantidad(),
							   fechaNumero,
							   prod.VerPrecio(),
							   prod.VerCosto()
							   );
				
				// lo envia al Gestor de Movimientos
				m.AgregarMovimiento(mov);
			}
			
			// se le resta la venta al usuario
			u.ModVenta(-1); 
		}
		todasLasVentas.push_back(v);
	}
	archivolectura.close();
	
	// se reescribe la venta con la venta ya marcada como eliminada
	if(encontrado){
		ofstream archivoescritura(m_nombreArchivo, ios::binary | ios::trunc); 
		for (size_t i = 0; i < todasLasVentas.size(); i++) {
			archivoescritura.write(reinterpret_cast<char*>(&todasLasVentas[i]), sizeof(Ventas));
		}
		archivoescritura.close();
		return true; 
	}
	return false; 
}
