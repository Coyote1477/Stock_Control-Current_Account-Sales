#ifndef GESTORMOVIMIENTO_H
#define GESTORMOVIMIENTO_H
#include <vector>
#include <string>
#include "Movimiento.h"
using namespace std;

class GestorMovimiento {
	vector<Movimiento> movimientos; 
	string m_nombrearchivo;
public:
	GestorMovimiento(string archi);
	void LeerArchivoMov();
	void ActualizarMovimientos();
	void AgregarMovimiento(Movimiento m);
	void EliminarMovimientos(int codigo, string color, string talle);
	void EliminarMovimientosPorCodigo(int codigo);
	vector<Movimiento> BuscarPorCodigo(int codigo);
	vector<Movimiento> BuscarMovimiento(int cod);
	vector<Movimiento> GetAllMovimientos();
};

#endif

