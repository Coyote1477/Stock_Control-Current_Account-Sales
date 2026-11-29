#ifndef GESTORMOVIMIENTOS_H
#define GESTORMOVIMIENTOS_H

#include <fstream>
#include <string>
#include <vector>
#include <cstring>
#include <stdexcept>

using namespace std;
struct MovimientoCC{
	int movId;
	int entidadId;    
	int fecha;
	int debe;
	int haber;
	int saldo;        
	char detalle[50];
	bool eliminado;    
};

class GestorMovimientos{
private:
	fstream m_archivo;
	int m_cant;
	
	void recalcularCantidad();
	
	MovimientoCC leer(int pos);
	void escribir(const MovimientoCC &m, int pos);
	
	int buscarPos(int movId);
	int calcularNuevoMovId(); 
	
public:
	GestorMovimientos(const string &nombreArch = "Movimientos.dat");
	~GestorMovimientos();

	vector<MovimientoCC> obtenerLista(int entidadId);

	bool eliminar(int movId);

	bool agregar(int fecha, int entidadId, int debe, int haber, const string &detalle);
	
	int getCantidad() const { return m_cant; }
};

#endif
