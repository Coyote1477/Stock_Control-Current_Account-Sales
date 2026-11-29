#include "GestorStock.h"
#include <fstream>
#include <algorithm>
#include <cstring>
#include "Funciones.h" 

using namespace std;

// toma el archivo binario y carga absolutamente todo el catálogo en un vector
GestorStock::GestorStock(string nombreArchivo) {
	m_nombreArchivo = nombreArchivo;
	items.clear();
	
	ifstream archi(m_nombreArchivo, ios::binary);
	if (archi.is_open()) {
		Item aux;
		while (archi.read(reinterpret_cast<char*>(&aux), sizeof(Item))) {
			items.push_back(aux);
		}
		archi.close();
	}
}


void GestorStock::ActualizarStock() {
	ofstream archi(m_nombreArchivo, ios::binary | ios::trunc); 
	if(!archi.is_open()) {
		return; 
	}
	
	for(size_t i=0; i<items.size(); ++i) {
		archi.write(reinterpret_cast<char*>(&items[i]), sizeof(Item));
	}		
	archi.close();
}

string GestorStock::AgregarItem(Item p){
	// busca si ya existe la misma variante
	for(size_t i=0; i<items.size(); ++i) {
		if(items[i].GetProd().VerCodigo() == p.GetProd().VerCodigo() &&
		   items[i].GetProd().VerColor() == p.GetProd().VerColor() &&
		   items[i].GetProd().VerTalle() == p.GetProd().VerTalle()) {
			
			// si existe, no crea un registro nuevo, le suma la cantidad nueva al stock viejo
			string aviso = items[i].Agregar_Restar_Cant(p.VerCant());
			ActualizarStock();
			return aviso;
		}
	}
	
	// si es una variante nueva, la agrega al vector
	items.push_back(p);
	
	ofstream archi(m_nombreArchivo, ios::binary | ios::app);
	if (archi.is_open()) {
		archi.write(reinterpret_cast<char*>(&p), sizeof(Item));
		archi.close();
	}
	return p.VerificarStock();
}

// eliminar por variante
void GestorStock::EliminarItem(int cod, string color, string talle) {
	for(size_t i=0; i<items.size(); ++i) {
		if(items[i].GetProd().VerCodigo() == cod &&
		   items[i].GetProd().VerColor() == color &&
		   items[i].GetProd().VerTalle() == talle) {
			
			eliminados.push_back(items[i]);
			
			items.erase(items.begin() + i);
			ActualizarStock(); 
			return;
		}
	}
}

// eliminar por codigo
void GestorStock::EliminarPorCodigo(int cod) {
	for(size_t i=0; i<items.size();++i) {
		if(items[i].GetProd().VerCodigo()==cod) {
			eliminados.push_back(items[i]);
			items.erase(items.begin() + i);
			ActualizarStock();
			return;
		}
	}
}

int GestorStock::BuscarItem(int codigo, string color, string talle){
	for(int i=0; i<items.size(); ++i) {
		if(items[i].GetProd().VerCodigo() == codigo &&
		   items[i].GetProd().VerColor() == color &&
		   items[i].GetProd().VerTalle() == talle) {
			return i; // devuelve la posición dentro del vector
		}
	}
	return -1;
}

// busca por codigo
int GestorStock::BuscarPorCodigo(int cod) {
	for(int i=0;i<items.size();i++) {
		if(items[i].GetProd().VerCodigo() == cod) {
			return i;
		}
	}
	return -1;
}

// busca en los eliminados temporales
int GestorStock::BuscarEliminado(int cod, string color, string talle) {
	for(int i=0; i<eliminados.size(); ++i) {
		if(eliminados[i].GetProd().VerCodigo() == cod &&
		   eliminados[i].GetProd().VerColor() == color &&
		   eliminados[i].GetProd().VerTalle() == talle) {
			return i;
		}
	}
	return -1;
}

Item GestorStock::MostrarItem(int i) {
	return items[i];
}
int GestorStock::CantItems(){
	return items.size();
}
vector<Item> &GestorStock::GetAllItems() {
	return this->items;
}

// resta unidad al stock cuando se vende
string GestorStock::VentaItem(int cod, string color, string talle) {
	int pos = BuscarItem(cod, color, talle);
	if(pos != -1) {
		string aviso = items[pos].Agregar_Restar_Cant(-1);
		
		if(items[pos].VerCant() <= 0) {
			ActualizarStock(); 
		} else {
			ActualizarStock();
		}
		return aviso;
	}
	return "";
}

// devuelve stock si se cancela la venta
string GestorStock::Cancelado(int cod, string color, string talle) {
	int pos = BuscarItem(cod,color, talle);
	string aviso;
	if(pos != -1) {
		aviso = items[pos].Agregar_Restar_Cant(1);
	} else {
		pos = BuscarEliminado(cod, color, talle);
		if(pos != -1) {
			items.push_back(eliminados[pos]);
			eliminados.erase(eliminados.begin() + pos);
		}
	}
	ActualizarStock();
	return aviso;
}

vector<Item> GestorStock::Buscar(string texto) {
	vector<Item> resultado;
	string textoMin = AMin(texto); 
	
	// permite buscar escribiendo partes del código, de la marca, del modelo o del color.
	for(auto &m : items) {
		Producto p = m.GetProd();
		if(AMin(to_string(p.VerCodigo())).find(textoMin) != string::npos ||
		   AMin(p.VerTipo()).find(textoMin) != string::npos ||
		   AMin(p.VerModelo()).find(textoMin) != string::npos ||
		   AMin(p.VerColor()).find(textoMin) != string::npos) {
			
			resultado.push_back(m);
		}
	}
	return resultado;
}

// cuando se cambia el precio a un producto, esta función recorre todo el vector y le aplica el cambio items asociados al codigo
void GestorStock::ModificarDatosBase(int codigo, string tipo, string modelo, 
									 long precio, long costo, string proveedor,
									 long stockmin, long stockmax) {
	for (auto &it : items) {
		if (it.GetProd().VerCodigo() == codigo) {
			Producto p = it.GetProd();
			Producto nuevoProd(p.VerCodigo(), tipo, modelo, p.VerColor(), precio, costo, p.VerTalle());
			it = Item(proveedor, nuevoProd, it.VerCant(), stockmin, stockmax);
		}
	}
	ActualizarStock();
}

void GestorStock::OrdenarPor(CriterioOrden c) {
	switch(c) {
	case CriterioOrden::PROVEEDOR: Ordenar(items, OrdenarPorProveedor); break;
	case CriterioOrden::CODIGO: Ordenar(items, OrdenarPorCodigo); break;
	case CriterioOrden::TIPO:   Ordenar(items, OrdenarPorTipo); break;
	case CriterioOrden::MODELO: Ordenar(items, OrdenarPorModelo); break;
	case CriterioOrden::COLOR:  Ordenar(items, OrdenarPorColor); break;
	case CriterioOrden::PRECIO: Ordenar(items, OrdenarPorPrecio); break;
	case CriterioOrden::COSTO:  Ordenar(items, OrdenarPorCosto); break;
	case CriterioOrden::TALLE:  Ordenar(items, OrdenarPorTalle); break;
	case CriterioOrden::CANTIDAD: Ordenar(items, OrdenarPorCant); break;
	default: break; 
	}
}


