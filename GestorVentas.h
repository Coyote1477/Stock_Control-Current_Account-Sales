#ifndef GESTORVENTAS_H
#define GESTORVENTAS_H
#include "Ventas.h"
#include "GestorUsuarios.h"
#include "GestorStock.h" 
#include <string>
#include <vector>
#include "GestorMovimientoIT.h"

using namespace std;

class GestorVentas{
	string m_nombreArchivo;
	
public:
	GestorVentas();
	
	bool registrarVenta(Ventas nuevaVenta);
	
	vector<Ventas> listarVentas();
	
	string generarBalance(GestorUsuario &u);
	
	bool cancelarVenta(int idVenta, GestorStock &g, GestorUsuario &u, GestorMovimiento &m);
};
#endif
