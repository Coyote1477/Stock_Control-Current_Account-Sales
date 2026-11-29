#ifndef ITEM_H
#define ITEM_H
#include "Producto.h"
#include <iostream>
#include <string>
#include <cstring>

using namespace std;

class Item {
private:
	char proveedor[50]; 
	
	Producto producto;
	int cant;
	int stock_min;
	int stock_max;
	
public:
	Item();
	Item(string proveedor, Producto p, int cant, int stock_min, int stock_max);
	
	string VerProveedor() const;
	
	Producto GetProd() const;
	int VerCant()const;
	int VerStockMin() const;
	int VerStockMax() const;
	string Agregar_Restar_Cant(int i);
	void AumentarCap(int i);
	void ReducirCap(int i);
	string VerificarStock() const;
};
ostream& operator<<(ostream& os, Item i);
#endif
