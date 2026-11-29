//#include <iostream>
//#include "Producto.h"
//#include "GestorStock.h"
//#include "Funciones.h"
//#include "Ventas.h"
//#include "GestorVentas.h"
//#include "GestorUsuarios.h"
//#include <algorithm>
//#include "Application.h"
//using namespace std;
//
//int main(int argc, char *argv[]) {
//	Producto p,nuevo;
//	int c, t, cant,cod,num,op, dato, opcion, pos;
//	string tipo, m, co, nombrearchivo, nombre, apellido, mail, reporte; 
//	float pr, costo;
//	char campo;
//	Usuario u;	
//	GestorStock g;
//	GestorVentas gestorv;
//	g.CargarStockInicio();
//	GestorUsuario gestoru("empleados.dat");
//	InicioSesion(gestoru);
//	do {
//		cout << "\n===== MENU ====="<<endl;
//		cout << "1. Registrar usuario"<<endl;
//		cout << "2. Editar perfil"<<endl;
//		cout << "3. Eliminar usuario"<<endl;
//		cout << "4. Cerrar sesion"<<endl;
//		cout << "5. Obtener lista de usuarios"<<endl;
//		cout << "6 - Mostrar todos los productos\n";
//		cout << "7 - Agregar producto\n";
//		cout << "8 - Eliminar producto\n";
//		cout << "9 - Buscar producto\n";
//		cout << "10 - Cargar stock desde archivo\n";
//		cout << "11 - Ordenar productos\n";
//		cout << "12 - Guardar stock\n";
//		cout << "13. Registrar Venta" << endl;
//		cout << "14. Ver Listado" << endl;
//		cout << "15. Ver Balance" << endl;
//		cout << "16. Cancelar Venta" << endl;
//		cout << "0. Salir" << endl;
//		cout << "Ingrese opcion: "<<endl;
//		cin >> opcion;
//		switch(opcion) {
//		case 1: 
//			cout << "Nombre: "; cin >> u.nombre;
//			cout << "Apellido: "; cin >> u.apellido;
//			cout << "Nacimiento: "; cin >> u.nacimiento;
//			cout << "Telefono: "; cin >> u.telefono;
//			cout << "Email: "; cin >> u.email;
//			cout << "Contrasenia: "; cin >> u.contrasenia;
//			
//			u.borrado = false;
//			if (gestoru.registrarUsuario(u)) {
//				cout << "Usuario registrado correctamente"<<endl;
//			}else {
//				cout << "ERROR: Ese usuario ya existe"<<endl;
//			}
//			break;
//		case 2: 
//			cin.clear();
//			cin.ignore(10000, '\n');
//			
//			cout << "Nombre: "; cin >> nombre;
//			cout << "Apellido: "; cin >> apellido;
//			cout << "Campo (t/e/c): "; cin >> campo;
//			
//			if (campo == 't' || campo == 'c') {
//				cout << "Nuevo valor: ";
//				cin >> dato;
//				gestoru.editarPerfil<int>(dato, campo, nombre, apellido);
//			} else {
//				cout << "Nuevo email: ";
//				cin >> mail;
//				gestoru.editarPerfil<string>(mail, campo, nombre, apellido);
//			}
//			break;
//		case 3: 
//			cout << "Nombre: "; cin >> nombre;
//			cout << "Apellido: "; cin >> apellido;
//			gestoru.eliminar(nombre, apellido);
//			break;
//		case 4: 
//			gestoru.cerrarSesion();
//			cout << ">>> Sesion cerrada. Debe iniciar nuevamente"<<endl;
//			// retornar al login obligatorio
//			InicioSesion(gestoru);
//			break;
//		case 5: {
//			int n = gestoru.obtenerCantidad();
//			for (int i = 0; i < n; ++i) {
//				u = gestoru.consultarDatos(i);
//				if (!u.borrado) {
//					cout << u.nombre << " " << u.apellido 
//					<< " - " << u.email << endl;
//				}
//			}
//			break;
//		}
//		case 6:
//			if(g.CantProductos()==0) {
//				cout<<"No hay productos en stock"<<endl;
//			}else{
//				for(int i=0;i<g.CantProductos();++i) {
//					cout<<g.MostrarProducto(i)<<endl;
//				}
//			}
//			break;
//		case 7:
//			p=CargarProducto();
//			g.AgregarProducto(p);
//			break;
//		case 8:
//			cout<<"Ingrese codigo del producto a eliminar: "<<endl;
//			cin>>cod;
//			g.EliminarProducto(cod);
//			break;
//		case 9: 
//			cout<<"Ingrese codigo del producto: "<<endl;
//			cin>>cod;
//			pos=g.BuscarProducto(cod);
//			if(pos!=-1) {
//				cout<<"1-Eliminar Producto"<<endl;
//				cout<<"2-Modificar Producto"<<endl;
//				cout<<"3-Reemplazar Producto"<<endl;
//				cin>>op;
//				while(op<1 || op>3) {
//					cout<<"Ingrese solo 1, 2 o 3"<<endl;
//					cin>>op;
//				}
//				switch(op) {
//				case 1: 
//					g.EliminarProducto(cod);
//					break;
//				case 2: 
//					cout<<"Que quieres modificar"<<endl;
//					cout<<"1-Codigo"<<endl<<"2-Tipo"<<endl<<"3-Modelo"<<endl
//						<<"4-Color"<<endl<<"5-Precio"<<endl<<"6-Costo"<<endl
//						<<"7-Talle"<<endl<<"8-Cant"<<endl;
//					cin>>num;
//					p=g.MostrarProducto(pos);
//					switch(num) {
//					case 1: 
//						cout<<"Ingresa nuevo codigo"<<endl;
//						cin>>c;
//						p.ModCodigo(c);
//						break;
//					case 2:
//						cout<<"Ingresa nuevo tipo"<<endl;
//						cin>>tipo;
//						p.ModTipo(tipo);
//						break;
//					case 3:
//						cout<<"Ingresa nuevo modelo"<<endl;
//						cin>>m;
//						p.ModModelo(m);
//						break;
//					case 4:
//						cout<<"Ingresa nuevo color"<<endl;
//						cin>>co;
//						p.ModColor(co);
//						break;
//					case 5:
//						cout<<"Ingresa nuevo precio"<<endl;
//						cin>>pr;
//						p.ModPrecio(pr);
//						break;
//					case 6:
//						cout<<"Ingresa nuevo costo"<<endl;
//						cin>>costo;
//						p.ModCosto(costo);
//						break;
//					case 7:
//						cout<<"Ingresa nuevo talle"<<endl;
//						cin>>t;
//						p.ModTalle(t);
//						break;
//					case 8:
//						cout<<"Ingresa nueva cant"<<endl;
//						cin>>cant;
//						p.ModCant(cant);
//						break;
//					}
//					g.ReemplazarProducto(cod,p);
//					break;
//				case 3:
//					nuevo=CargarProducto();
//					g.ReemplazarProducto(cod,nuevo);
//					break;
//				}
//			}
//			break; 
//		case 10: 
//			cout<<"Introduce archivo de texto de donde cargaras los datos: "<<endl;
//			cin>>nombrearchivo;
//			g.CargarNuevoStock(nombrearchivo);
//			break;
//		case 11: 
//			cout<<"Ordenar por"<<endl;
//			cout<<"1-Codigo"<<endl<<"2-Tipo"<<endl<<"3-Modelo"<<endl
//				<<"4-Color"<<endl<<"5-Precio"<<endl<<"6-Costo"<<endl
//				<<"7-Talle"<<endl<<"8-Cant"<<endl;
//			cin>>op;
//			switch(op) {
//			case 1:Ordenar(g.GetAllProducts(),OrdenarPorCodigo); break;
//			case 2:Ordenar(g.GetAllProducts(),OrdenarPorTipo); break;
//			case 3:Ordenar(g.GetAllProducts(),OrdenarPorModelo); break;
//			case 4:Ordenar(g.GetAllProducts(),OrdenarPorColor); break;
//			case 5:Ordenar(g.GetAllProducts(),OrdenarPorPrecio); break;
//			case 6:Ordenar(g.GetAllProducts(),OrdenarPorCosto); break;
//			case 7:Ordenar(g.GetAllProducts(),OrdenarPorTalle); break;
//			case 8:Ordenar(g.GetAllProducts(),OrdenarPorCant); break;
//			}
//			g.ActualizarStock();
//			cout<<"Productos ordenados"<<endl;
//			break;
//		case 12:
//			g.ActualizarStock();
//			cout<<"Stock guardado correctamente"<<endl;
//			break;
//		case 13:{
//			Ventas nuevaVenta = ventanadecarga(g, gestoru);
//			if (gestorv.registrarVenta(nuevaVenta)){
//				cout << "Venta guardada exitosamente" << endl;
//			} else {
//				cout << "No se pudo guardar el archivo." << endl;
//			}
//			break;
//		}
//		case 14:{
//				vector<Ventas> lista = gestorv.listarVentas();
//				
//				if (lista.size() == 0) {
//					cout << "No hay ventas registradas." << endl;
//				} else {
//					cout << "LISTADO DE VENTAS" << endl;
//					
//					cout << "ID\tFecha\t\tVendedor\t\tProd\tPrecio" << endl;
//				
//					for (size_t i = 0; i < lista.size(); i++){
//						
//						cout << lista[i].GetIdVenta() << "\t"
//							<< lista[i].Fecha() << "\t"
//							<< lista[i].GetapeUsuario() << " " << lista[i].GetnombreUsuario() << "\t\t"
//							<< lista[i].VerCodProducto() << "\t"
//							<< "$" << lista[i].PrecioVenta() << endl;
//					}
//				}
//				cout << endl; 
//				break;
//		}	
//		case 15:
//					reporte = gestorv.generarBalance(gestoru);
//					cout << "Reporte:" << endl;
//					cout << reporte << endl;
//					break;
//		case 16:
//				cout << "Ingrese codigo de venta a cancelar: ";
//				cin >> cod;
//				
//				if(gestorv.cancelarVenta(cod, g, gestoru)){
//					cout << "Venta eliminada correctamente." << endl;
//				}else{
//					cout << "Producto no encontrado." << endl;
//				}
//				break;
//		default:
//		cout << "Opcion invalida" << endl;
//		break;
//		}
//	}while(opcion!=0);
//	return 0;
//}
