#include "Item.h"
#include <cstring> 

Item::Item() {
	strcpy(proveedor, ""); 
	cant = 0;
	stock_min = 0;
	stock_max = 0;
}

Item::Item(string proveedor, Producto p, int cant, int stock_min, int stock_max) {
	strncpy(this->proveedor, proveedor.c_str(), 49);
	this->proveedor[49] = '\0'; 
	
	this->producto = p;
	this->cant = cant;
	this->stock_min = stock_min;
	this->stock_max = stock_max;
}

string Item::VerProveedor() const { return string(proveedor); }

Producto Item::GetProd() const { return producto; }
int Item::VerCant() const { return cant; }
int Item::VerStockMin() const { return stock_min; }
int Item::VerStockMax() const { return stock_max; }

string Item::Agregar_Restar_Cant(int i) {
	cant += i;
	if (cant < 0) cant = 0; 
	return VerificarStock();
}

void Item::AumentarCap(int i) { stock_max += i; }
void Item::ReducirCap(int i) { stock_min += i; } 

string Item::VerificarStock() const {
	if(cant < stock_min) return "El producto se encuentra por debajo del stock mínimo.";
	if(cant > stock_max) return "El producto superó el stock máximo.";
	return "";
}

ostream& operator<<(ostream& os, Item i) {
	Producto p = i.GetProd();
	os << "Proveedor: " << i.VerProveedor()
		<< " | Codigo: " << p.VerCodigo()
		<< " | Tipo: " << p.VerTipo()
		<< " | Modelo: " << p.VerModelo()
		<< " | Color: " << p.VerColor()
		<< " | Precio: " << p.VerPrecio()
		<< " | Costo: " << p.VerCosto()
		<< " | Talle: " << p.VerTalle()
		<< " | Cantidad: " << i.VerCant()
		<< " | Stock minimo: " << i.VerStockMin()
		<< " | Stock maximo: " << i.VerStockMax();
	return os;
}
