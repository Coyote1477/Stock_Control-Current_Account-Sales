#ifndef GESTORSTOCK_H
#define GESTORSTOCK_H

#include "Item.h"
#include <string>
#include <vector>

using namespace std;

class GestorStock {
	vector<Item> items;
	vector<Item> eliminados;
	string m_nombreArchivo; 
	
public:
	GestorStock(string nombreArchivo);
	
	void ActualizarStock();
	string AgregarItem(Item p);
	void ModificarItem(Item p);
	void EliminarItem(int cod, string color, string talle);
	void EliminarPorCodigo(int cod);
	int BuscarPorCodigo(int cod);
	int BuscarItem(int cod, string color, string talle);
	int BuscarEliminado(int cod, string color, string talle);
	Item MostrarItem(int i);
	vector<Item> &GetAllItems();
	int CantItems();
	string VentaItem(int cod, string color, string talle);
	string Cancelado(int cod, string color, string talle);
	vector<Item> Buscar(string texto);
	void ModificarDatosBase(int codigo, string tipo, string modelo, 
							long precio, long costo, string proveedor, 
							long stockmin, long stockmax); 
	enum class CriterioOrden {
		PROVEEDOR, CODIGO, TIPO, MODELO, COLOR, 
		PRECIO, COSTO, TALLE, CANTIDAD, 
		STOCK_MIN, STOCK_MAX
	};
	void OrdenarPor(CriterioOrden c); 
};

#endif
