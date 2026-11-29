#include "Funciones.h"
#include <fstream>
#include <string>
#include <vector>
#include <cstring> 
#include <stdexcept> 
#include <sstream>
#include <wx/string.h>

using namespace std;

vector<Item> LeerArchivoStock(string nombrearchivo) {
	ifstream archi(nombrearchivo);
	vector<Item> v;
	
	if(!archi.is_open()) {
		return v; 
	}
	string linea;
	
	while(getline(archi, linea)) {
		stringstream ss(linea);
		string proveedor;
		string codigoStr, tipo, modelo, color,
			precioStr, costoStr, talle,
			cantStr, stockMinStr, stockMaxStr;
			
		getline(ss, proveedor, '|');
		getline(ss, codigoStr, '|');
		getline(ss, tipo, '|');
		getline(ss, modelo, '|');
		getline(ss, color, '|');
		getline(ss, precioStr, '|');
		getline(ss, costoStr, '|');
		getline(ss, talle, '|');
		getline(ss, cantStr, '|');
		getline(ss, stockMinStr, '|');
		getline(ss, stockMaxStr, '|');
		
		// pasa los textos a números
		int codigo = stoi(codigoStr);
		float precio = stof(precioStr);
		float costo = stof(costoStr);
		int cant = stoi(cantStr);
		int stock_min = stoi(stockMinStr);
		int stock_max = stoi(stockMaxStr);
		
		// arma el producto base
		Producto pr(codigo, tipo, modelo, color, precio, costo, talle);
		Item it(proveedor, pr, cant, stock_min, stock_max);
		v.push_back(it);
	}
	archi.close();
	return v;
}

// funciones de ordenamiento 
bool OrdenarPorProveedor(const Item &a, const Item &b) {
	return AMin(a.VerProveedor()) < AMin(b.VerProveedor());
}

bool OrdenarPorCodigo(const Item &a, const Item &b) {
	return a.GetProd().VerCodigo() < b.GetProd().VerCodigo();
} 
bool OrdenarPorTipo(const Item &a, const Item &b) {
	return AMin(a.GetProd().VerTipo()) < AMin(b.GetProd().VerTipo());
}
bool OrdenarPorModelo(const Item &a, const Item &b) {
	return AMin(a.GetProd().VerModelo()) < AMin(b.GetProd().VerModelo());
}
bool OrdenarPorColor(const Item &a, const Item &b) {
	return a.GetProd().VerColor() < b.GetProd().VerColor();
}
bool OrdenarPorPrecio(const Item &a, const Item &b) {
	return a.GetProd().VerPrecio() < b.GetProd().VerPrecio();
}
bool OrdenarPorCosto(const Item &a, const Item &b) {
	return a.GetProd().VerCosto() < b.GetProd().VerCosto();
}
bool OrdenarPorTalle(const Item &a, const Item &b) {
	return a.GetProd().VerTalle() <  b.GetProd().VerTalle();
}
bool OrdenarPorCant(const Item &a, const Item &b) {
	return a.VerCant() < b.VerCant();
}
bool OrdenarPorStockMin(const Item &a, const Item &b) {
	return a.VerStockMin() < b.VerStockMin();
}
bool OrdenarPorStockMax(const Item &a, const Item &b) {
	return a.VerStockMax() < b.VerStockMax();;
}

// pasa texto a miniscula
string AMin(string texto) {
	for (size_t i = 0; i < texto.size(); i++) {
		texto[i] = tolower(static_cast<unsigned char>(texto[i]));
	}
	return texto;
}

//validaciones
string ValidarProducto(const Producto &p) {
	if (p.VerCodigo() <= 0) return "Código inválido (debe ser > 0)";
	if (p.VerTipo().empty()) return "El tipo no puede estar vacío";
	
	if(p.VerTipo().size()>50) return "El tipo es muy largo"; 
	
	if (p.VerModelo().empty()) return "El modelo no puede estar vacío";
	if(p.VerModelo().size()>50) return "El modelo es muy largo";
	if (p.VerColor().empty()) return "El color no puede estar vacío";
	if(p.VerColor().size()>50) return "El color es muy largo";
	
	if (p.VerPrecio() <= 0) return "El precio debe ser mayor que 0";
	if (p.VerCosto() < 0) return "El costo no puede ser negativo";
	
	if (!p.VerTalle().empty()) {
		long talleNum;
		if (!wxString(p.VerTalle()).ToLong(&talleNum)) {
			if(talleNum<0) return "El talle no puede ser negativo";
		}
	}
	return "";
}

string ValidarItem(const Item &i) {
	if (i.VerCant() < 0) return "La cantidad no puede ser negativa";
	if (i.VerStockMin() < 0) return "El stock mínimo no puede ser negativo";
	if (i.VerStockMax() <= 0) return "El stock máximo debe ser mayor que 0";
	
	if (i.VerStockMin() > i.VerStockMax()) return "El stock mínimo no puede ser mayor al máximo";
	return "";
}

string ValidarUsuario(const Usuario &u) {
	if (strlen(u.nombre) < 2)
		return "El nombre debe tener al menos 2 caracteres";
	if (strlen(u.apellido) < 2)
		return "El apellido debe tener al menos 2 caracteres";
	if (u.telefono <= 0)
		return "El teléfono debe ser un número válido";
	
	if (strlen(u.email) < 5 || strchr(u.email, '@') == nullptr)
		return "Email inválido";
	
	if (u.contrasenia <= 999)  
		return "La contraseña debe tener al menos 4 números";
	return "";  
}

string ValidarVentas(Ventas v) {
	if (v.GetIdVenta() <= 0) return "Código de venta inválido (debe ser > 0)";
	if (v.VerCodProducto() <= 0) return "Código de producto inválido (debe ser > 0)";
	
	if (v.Fecha() < 20000101) return "La fecha es inválida"; 
	
	return ""; 
}


