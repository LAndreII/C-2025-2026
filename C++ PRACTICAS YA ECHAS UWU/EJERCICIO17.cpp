#include<iostream>
#include<cctype>
#include<string>
#define N 50

using namespace std;
#ifdef MAIN17


struct Producto
{
	int id;
	string nombre;
	int stock;
	int precio;
};

void Registrar(Producto Productos[], int& contador);
void Consultar(Producto Productos[], int& contador);
void Actualizar(Producto Productos[], int& contador);
void Eliminar(Producto Productos[], int& contador);
void OrdenarNombre(Producto Productos[], int& contador);

int main() {
	int op;

	Producto* Productos = new Producto[N];
	int contador = 0;
	do
	{


		cout << " ------ MENU -----"<<endl;
		cout << " ----- 1.REGISTRAR-----"<<endl;
		cout << "-----2.CONSULTAR-------" << endl;
		cout << "-----3.ACTUALIZAR STOCK------" << endl;
		cout << "-------4.ELIMINAR--------" << endl;
		cout << "---------5.ORDENAR POR NOMBRE--------" << endl;
		cout << "-----------6.SALIR---------" << endl;
		cin >> op;
		switch (op)
		{
		case 1:
			Registrar(Productos, contador);
			break;
		case 2:			
			Consultar(Productos, contador);
			break;
		case 3:
			Actualizar(Productos, contador);
			break;
		case 4:
			Eliminar(Productos, contador);
			break;
		case 5:
			OrdenarNombre(Productos, contador);
			break;
		case 6:
			break;
		}
	} while (op != 6);
	delete[] Productos;
}


void Registrar(Producto Productos[], int& contador){

	int op;
	do
	{
		cout << "----DESEAS REGISTRAR PRODUCTO-------------" << endl << " 1 = SI " <<endl << " 2 = NO"<<endl;
		cin >> op;

		switch (op)
		{
		case 1:
			if (contador > 50) {

				cout << " LOS PRODUCTOS YA ESTAN LLENOS NO SE PUEDE INGRESAR MAS " << endl;
				return;
			}

			else
			{
				cout << " INGRESE EL ID DEL PRODUCTO " << contador + 1 << endl; cin >> Productos[contador].id;
				cout << " INGRESE EL NOMBRE DEL PRODUCTO " << endl;
				getline(cin, Productos[contador].nombre);
				for (int i = 0; Productos[contador].nombre[i] != '\0'; i++)
				{
					Productos[contador].nombre[i] = toupper(Productos[contador].nombre[i]);
				}
				cout << " INGRE EL STOCK " << endl; cin >> Productos[contador].stock;
				cout << " INGRESE EL PRECIO DEL PRODUCTO " << endl; cin >> Productos[contador].precio;
				contador++;
			}
			break;
		case 2:
			cout << " FUE PE SALIMOS DEL SISTEMA" << endl;
			break;
		}
	} while (op != 2);
}
void Consultar(Producto Productos[], int& contador){


	int op, c;
	do
	{
		cout << "----DESEAS CONSULTAR PRODUCTO-------------" << endl << " 1 = SI " << endl << " 2 = NO" << endl;
		cin >> op;

		switch (op)
		{
		case 1:
			cout << " INGRESE EL ID A CONSULTAR " << endl; cin >> c;
			for (int i = 0; i < contador; i++)
			{
				if (Productos[i].id == c) {


					cout << " EL ID DEL PRODUCTO " << Productos[i].id;
					cout << " INGRESE EL NOMBRE DEL PRODUCTO " << Productos[i].nombre<<endl;
					cout << " INGRE EL STOCK " << Productos[i].stock<<endl;
					cout << " INGRESE EL PRECIO DEL PRODUCTO " << Productos[i].precio<<endl;
				}
				else
				{
					cout << " NO EXISTE PE COMPARE SAFAAAAAAAAAAAAAAAAAAAA" << endl;
				}
			}
			break;
		case 2:
			cout << " FUE PE SALIMOS DEL SISTEMA" << endl;
			break;
		}
	} while (op != 2);
}
void Actualizar(Producto Productos[], int& contador){
	int op, c;
	do
	{
		cout << "----DESEAS ACTUALIZAR EL STOCK DE ALGUN PRODUCTO-------------" << endl << " 1 = SI " << endl << " 2 = NO" << endl;
		cin >> op;

		switch (op)
		{
		case 1:
			cout << " INGRESE EL ID A ACTUALIZAR DEL PRODUCTO  " << endl; cin >> c;
			for (int i = 0; i < contador; i++)
			{
				if (Productos[i].id == c) {

					cout << " EL ID DEL PRODUCTO " << Productos[i].id;
					cout << " EL NOMBRE DEL PRODUCTO " << Productos[i].nombre << endl;
					cout << "  EL STOCK " << Productos[i].stock << endl;
					cout << "  EL PRECIO DEL PRODUCTO " << Productos[i].precio << endl;
					cout << " INGRESE EL NUEVO STOCK DISPONIBLE " << endl; cin >> Productos[i].stock;
				
				}
				else
				{
					cout << " NO EXISTE PE COMPARE SAFAAAAAAAAAAAAAAAAAAAA"<<endl;
				}
			}
			break;
		case 2:
			cout << " FUE PE SALIMOS DEL SISTEMA" << endl;
			break;
		}
	} while (op != 2);
}
void Eliminar(Producto Productos[], int& contador){

	int op, c;
	do
	{
		cout << "----ELIMINAR  ALGUN PRODUCTO-------------" << endl << " 1 = SI " << endl << " 2 = NO" << endl;
		cin >> op;

		switch (op)
		{
		case 1:
			cout << " INGRESE EL ID A ELIMINAR DEL PRODUCTO  " << endl; cin >> c;
			for (int i = 0; i < contador; i++)
			{
				if (Productos[i].id == c) {
					for (int j = i; j < contador - 1; j++)
					{
						Productos[j] = Productos[j + 1];
					}
					contador--;
				}
			}
			break;
		case 2:
			cout << " FUE PE SALIMOS DEL SISTEMA" << endl;
			break;
		}
	} while (op != 2);
}
void OrdenarNombre(Producto Productos[], int& contador){

	int vt = 0;
	cout << "OKEY LO ORDENARE CON NOMBRE BRODER MUUUUUUUUUU" << endl;
	if(contador<=1){
		cout << " BRODER NO HAY DATOS PARA ORDENAR ASI QUE SAFA" << endl;
		return;
	}

	for (int i = 0; i < contador - 1; i++)
	{
		for (int j = 0; j < contador - i - 1; j++) {
			if (Productos[j].nombre > Productos[j + 1].nombre) {
				Producto temporal = Productos[j];
				Productos[j] = Productos[j + 1];
				Productos[j + 1] = temporal;

			}
		}
	}
	for (int i = 0; i < contador; i++) {

		vt += Productos[i].precio;
	}
	cout << " EL TOTAL DE  LOS PRECIOS DE LOS PRODUCTOS EXISTENTES ES:" << endl << vt;


}
#endif // MAIN17