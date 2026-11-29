#include "GestorMovimiento.h"
#include <fstream>
using namespace std;

GestorMovimiento::GestorMovimiento(string archi) : m_nombrearchivo(archi) {
	//Creamos el archivo de movimiento si no existe
//	ofstream crear(m_nombrearchivo, ios::binary | ios::app);
//	crear.close();
	LeerArchivoMov();
}
void GestorMovimiento::LeerArchivoMov() {
	cout<<"Leyendo archivo"<<endl;
	ifstream archi(m_nombrearchivo, ios::binary);
	if(!archi.is_open()) {
		cout<<"No se pudo abrir el archivo: Movimientos.dat"<<endl; 
	}
	
	Movimiento m;
	while(archi.read(reinterpret_cast<char*>(&m), sizeof(m))) {
		movimientos.push_back(m);
	}
	
	archi.close();
}
void GestorMovimiento::ActualizarMovimientos() {
	ofstream archi(m_nombrearchivo, ios::binary | ios::trunc);
	
	if(!archi.is_open()) {
		cout<<"No se pudo abrir el archivo: Movimientos.dat"<<endl; 
	}
	
	for (auto &m : movimientos) {
		archi.write(reinterpret_cast<char*>(&m), sizeof(Movimiento));
	}
}
void GestorMovimiento::AgregarMovimiento(Movimiento m) {
	movimientos.push_back(m);
	ActualizarMovimientos();
}
vector<Movimiento> GestorMovimiento::BuscarPorCodigo(int cod) {
	vector<Movimiento> resultado;
	for(auto &m: movimientos) {
		if(m.ObtCodigo()==cod) {
			resultado.push_back(m);
		}
	}
	return resultado;
}

vector<Movimiento> GestorMovimiento::GetAllMovimientos() {
	return movimientos;
}
void GestorMovimiento::EliminarMovimientos(int codigo, string color, string talle) {
	vector<Movimiento> nuevos;
	for (auto &m : movimientos) {
		if (!(m.ObtCodigo() == codigo &&
			  m.ObtColor() == color &&
			  m.ObtTalle() == talle)) {
			
			nuevos.push_back(m);
		}
	}
	
	movimientos = nuevos;
	ActualizarMovimientos();
}
void GestorMovimiento::EliminarMovimientosPorCodigo(int codigo) {
	vector<Movimiento> nuevos;
	
	for (auto &m : movimientos) {
		if (m.ObtCodigo() != codigo) {
			nuevos.push_back(m);
		}
	}
	
	movimientos = nuevos;
	ActualizarMovimientos();
}


