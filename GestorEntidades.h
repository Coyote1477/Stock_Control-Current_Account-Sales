#ifndef GESTORENTIDADES_H
#define GESTORENTIDADES_H

#include <fstream>
#include <string>
#include <vector>
#include <cstring>
#include <stdexcept>

using namespace std;


struct Entidad{
	int id;            
	int cuil;
	char nombre[40];
	int saldo;         
	int fmax;
	char condPago[15];
	int limCredito;
	bool eliminado;    
};

class GestorEntidades{
private:
	fstream m_archivo;
	int m_cant;
	
	void recalcularCantidad();
	
	void escribir(const Entidad &e, int pos);
	Entidad leer(int pos);
	
	int buscarPosPorId(int id);
	
public:
	GestorEntidades(const string &nombreArch);
	~GestorEntidades();
	
	bool agregar(int id, int cuil, int fmax, int saldo, const string &nombre);
	bool eliminar(int id);
	
	Entidad obtener(int id);
	
	vector<Entidad> obtenerTodos();
	
	int getCantidad() const { return m_cant; }
	
	int buscarIdPorCuil(int cuil);
	int asignarNuevoId();
	bool actualizar(const Entidad &e);
	int buscarIdPorNombre(const string& nombre);
};
#endif
