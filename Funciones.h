#ifndef FUNCIONES_H
#define FUNCIONES_H

#include "Item.h"
#include "Ventas.h"
#include "GestorUsuarios.h" 
#include <vector>
#include <string>
#include <algorithm> 

using namespace std;
vector<Item> LeerArchivoStock(string nombrearchivo);

template<typename T> 
void Ordenar(vector<T> &v, bool(*criterio)(const T&,const T&)) {
	sort(v.begin(), v.end(), criterio);
}
bool OrdenarPorProveedor(const Item &a, const Item &b);
bool OrdenarPorCodigo(const Item &a, const Item &b);
bool OrdenarPorTipo(const Item &a, const Item &b);
bool OrdenarPorModelo(const Item &a, const Item &b);
bool OrdenarPorColor(const Item &a, const Item &b);
bool OrdenarPorPrecio(const Item &a, const Item &b);
bool OrdenarPorCosto(const Item &a, const Item &b);
bool OrdenarPorTalle(const Item &a, const Item &b);
bool OrdenarPorCant(const Item &a, const Item &b);
bool OrdenarPorStockMin(const Item &a, const Item &b);
bool OrdenarPorStockMax(const Item &a, const Item &b);
string AMin(string texto);
string ValidarProducto(const Producto &p);
string ValidarItem(const Item &p);
string ValidarUsuario(const Usuario &u);
string ValidarVentas(Ventas v);

#endif
