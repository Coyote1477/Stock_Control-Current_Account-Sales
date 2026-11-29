#ifndef VENTAS_H
#define VENTAS_H
#include <string> 
#include <string>
using namespace std;

class Ventas {
private:
	int m_idVenta;
	int m_idEmpleado;    
	int m_codigoProducto;
	char m_colorProducto[30];
	char m_talleProducto[10];
	long m_fecha;        
	int m_metodoPago;
	char m_detallePago[100]; 
	float m_precioVenta;
	float m_costo;
	int m_cantidad;      
	bool m_eliminado;
	float m_porcentajeAjuste;
	
public:
	Ventas();
	
	void IdVenta(int id);
	void IdEmpleado(int id);
	void CodigoProducto(int id);
	void ColorProducto(string c);
	void TalleProducto(string t);
	void Fecha(long f);
	void MetodoPago(int m);
	void DetallePago(std::string detalle); 
	void PrecioVenta(float p);
	void Costo(float c);
	void Cantidad(int c);
	void Eliminado(bool e);
	void PorcentajeAjuste(float p);
	
	int GetIdVenta();
	int GetIdEmpleado();
	int VerCodProducto();
	const char* VerColorProducto();
	const char* VerTalleProducto();
	long Fecha();
	int MetodoPago();
	const char* DetallePago(); 
	float PrecioVenta();
	float Costo();
	int Cantidad();
	bool Eliminado();
	float PorcentajeAjuste();
};

#endif
