#include "Ventas.h"
#include <cstring>
#include <string>

Ventas::Ventas() {
	m_idVenta = 0;
	m_idEmpleado = 0;
	m_codigoProducto = 0;
	strcpy(m_colorProducto,"");
	strcpy(m_talleProducto,"");
	m_fecha = 0;
	m_metodoPago = 0;
	std::strcpy(m_detallePago, ""); 
	m_precioVenta = 0.0;
	m_costo = 0.0;
	m_cantidad = 1; 
	m_eliminado = false;
	m_porcentajeAjuste = 0.0;
}

void Ventas::IdVenta(int id) {
	if (id >= 0) m_idVenta = id;
}

void Ventas::IdEmpleado(int id) {
	if (id >= 0) m_idEmpleado = id;
}

void Ventas::CodigoProducto(int id) {
	if (id > 0) m_codigoProducto = id;
}

void Ventas::ColorProducto(std::string c) {
	strncpy(m_colorProducto, c.c_str(), sizeof(m_colorProducto));
	m_colorProducto[sizeof(m_colorProducto)-1] = '\0';
}

void Ventas::TalleProducto(std::string t) {
	strncpy(m_talleProducto, t.c_str(), sizeof(m_talleProducto));
	m_talleProducto[sizeof(m_talleProducto)-1] = '\0';
}

void Ventas::Fecha(long f) {
	if (f > 20000101) m_fecha = f;
}

void Ventas::MetodoPago(int m) {
	if (m >= 0 && m <= 20) m_metodoPago = m;
}

void Ventas::PrecioVenta(float p) {
	if (p >= 0) m_precioVenta = p;
}

void Ventas::Costo(float c) {
	if (c >= 0) m_costo = c;
}

void Ventas::Cantidad(int c) {
	if (c >= 1) m_cantidad = c;
}

void Ventas::Eliminado(bool e) {
	m_eliminado = e;
}

int Ventas::GetIdVenta() { return m_idVenta; }
int Ventas::GetIdEmpleado() { return m_idEmpleado; }
int Ventas::VerCodProducto() { return m_codigoProducto; }
const char* Ventas::VerColorProducto() { return m_colorProducto; }
const char* Ventas::VerTalleProducto() { return m_talleProducto; }
long Ventas::Fecha() { return m_fecha; }
int Ventas::MetodoPago() { return m_metodoPago; }
float Ventas::PrecioVenta() { return m_precioVenta; }
float Ventas::Costo() { return m_costo; }
int Ventas::Cantidad() { return m_cantidad; }
bool Ventas::Eliminado() { return m_eliminado; }


void Ventas::DetallePago(std::string detalle) {
	strncpy(m_detallePago, detalle.c_str(), 49);
	m_detallePago[49] = '\0'; 
}

const char* Ventas::DetallePago() { 
	return m_detallePago; 
}

void Ventas::PorcentajeAjuste(float p) {
	m_porcentajeAjuste = p;
}

float Ventas::PorcentajeAjuste() {
	return m_porcentajeAjuste;
}
