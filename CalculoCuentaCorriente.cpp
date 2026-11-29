#include "CalculoCuentaCorriente.h"

CalculoCuentaCorriente::CalculoCuentaCorriente(GestorMovimientos &gm)
	: m_gm(gm){
}

// recibe lista y calcula el saldo histórico
void CalculoCuentaCorriente::completarSaldos(vector<MovimientoCC> &lista){
	
	// ordena la lista utilizando una función externa (ordenarPorId)
	sort(lista.begin(), lista.end(), ordenarPorId);
	
	int saldoAcum = 0;
	
	for(size_t i = 0; i < lista.size(); i++){
		// debe
		saldoAcum += lista[i].debe;
		// paga
		saldoAcum -= lista[i].haber;
		
		lista[i].saldo = saldoAcum;
	}
}

// busca todos los movimientos de un cliente/proveedor y devuelve su ficha contable
vector<MovimientoCC> CalculoCuentaCorriente::obtenerListaConSaldos(int entidadId)
{
	vector<MovimientoCC> lista = m_gm.obtenerLista(entidadId);	
	
	//se ordena de mas viejo a mas nuevo
	sort(lista.begin(), lista.end(), [](const MovimientoCC &a, const MovimientoCC &b){
		return a.fecha < b.fecha;
	});
	
	int saldoAcumulado = 0;
	
	for(size_t i = 0; i < lista.size(); i++){
		saldoAcumulado += lista[i].debe;
		saldoAcumulado -= lista[i].haber;
		lista[i].saldo = saldoAcumulado;
	}
	
	return lista;
}
