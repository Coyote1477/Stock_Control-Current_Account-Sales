#include "GestorMovimientoIT.h"
#include <fstream>
using namespace std;

GestorMovimiento::GestorMovimiento(string archi) : m_nombrearchivo(archi) {
	LeerArchivoMov();
}

void GestorMovimiento::LeerArchivoMov() {
	cout<<"Leyendo archivo"<<endl;
	
	ifstream archi(m_nombrearchivo, ios::binary);
	if(!archi.is_open()) {
		cout<<"No se pudo abrir el archivo: Movimientos.dat"<<endl; 
	}
	
	Movimiento m;
	
	// mientras extrae bytes del tamaño exacto de un movimiento, los mete adentro del vector movimientos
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
//utiliza el vector
vector<Movimiento> GestorMovimiento::BuscarPorCodigo(int cod) {
	vector<Movimiento> resultado;
	for(auto &m: movimientos) {
		if(m.ObtCodigo()==cod) {
			resultado.push_back(m);
		}
	}
	return resultado;
}

// retorna todo el historial 
vector<Movimiento> GestorMovimiento::GetAllMovimientos() {
	return movimientos;
}

// crea un vector temporal y copia todos los registros excepto el que se quiere eliminar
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

// borra por codigo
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
