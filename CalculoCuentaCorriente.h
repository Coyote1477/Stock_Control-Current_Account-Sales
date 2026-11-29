#ifndef CALCULOCUENTACORRIENTE_H
#define CALCULOCUENTACORRIENTE_H

#include <vector>
#include <algorithm>

#include "GestorMovimientosCC.h"

using namespace std;

class CalculoCuentaCorriente{
private:
	GestorMovimientos &m_gm;
	
	static bool ordenarPorId(const MovimientoCC &a, const MovimientoCC &b){
		return a.movId < b.movId;
	}
		
public:
			CalculoCuentaCorriente(GestorMovimientos &gm);
			
			void completarSaldos(vector<MovimientoCC> &lista);
			
			vector<MovimientoCC> obtenerListaConSaldos(int entidadId);
};

#endif
