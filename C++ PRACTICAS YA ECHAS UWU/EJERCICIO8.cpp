#include <iostream>
#include <conio.h>
#include "Util.h"
using namespace std;
#define FIL 3
#define COL 3

#ifdef MAIN8
int matriz[FIL][COL];//Declaracion de la Matriz
void Ingreso(void) {
	cout << "---- Ingreso Matriz 3*3 Estatica ----" << endl;
	cout << "Ingrese los elementos de la matriz 3x3:\n";//***********
	for (int f = 0; f < FIL; f++) {
		for (int c = 0; c < COL; c++) {
			cout << "Matriz[" << f << "][" << c << "]: ";
			cin >> matriz[f][c];
		}
	}
}
void listado(void) {
	cout << "\n---- Listado Matriz 3x3 Estatica ----\n";
	for (int f = 0; f < FIL; f++) {
		for (int c = 0; c < COL; c++)
			if (matriz[f][c] != -99)
				cout << "Matriz[" << f << "][" << c << "]: " << matriz[f][c] << "\t";
		cout << endl;
	}
}
void consulta() {
	int num_consulta;
	bool encontrado = false;
	cout << "Ingrese Numeroa Buscar en la Matriz: "; cin >> num_consulta;
	for (int f = 0; f < FIL and encontrado == false; f++) {
		for (int c = 0; c < COL and encontrado == false; c++) {
			if (matriz[f][c] == num_consulta) {
				cout << "El numero fue encontrado en la Fila: " << f << ", Columna: " << c << endl;
				encontrado = true; //se convierte en true si se encuentra el numero
			}
		}
	}
	if (encontrado == false)
		cout << "El numero No fue encontrado" << endl;
}
void eliminacion(void) {
	//En una Matriz estatica solo existe la eliminacion logica
	cout << "\n---- Elimando Matriz 3x3 Estatica ----\n";
	int num_eliminar;
	bool encontrado = false;
	cout << "Ingrese Numeroca Eliminar en la Matriz: "; cin >> num_eliminar;
	for (int f = 0; f < FIL and encontrado == false; f++) {
		for (int c = 0; c < COL and encontrado == false; c++) {
			if (matriz[f][c] == num_eliminar) {
				matriz[f][c] = -99;
				cout << "Numero Eliminado!!!!!" << endl;
				encontrado = true; //se convierte en true si se encuentra el numero
			}
		}
	}
	if (encontrado == false)
		cout << "El numero No fue encontrado" << endl;
}
int main()
{
	cout << "Trabajando con Arrays Bidimensionales Estaticas - MENU" << endl;

	int op;
	do {
		system("cls");//limpia pantalla
		cout << "\n=== MENU ===\n";
		cout << "1. Ingreso a Matriz\n";
		cout << "2. Listado a Matriz\n";
		cout << "3. Consulta a Matriz\n";
		cout << "4. Eliminacion en Matriz\n";
		cout << "5. Ordenamiento en Matriz\n";
		cout << "6. Salir\n";
		cout << "Ingrese una opcion: "; cin >> op;
		switch (op) {
		case 1:Ingreso(); break;
		case 2:listado(); break;
		case 3:consulta(); break;
		case 4:eliminacion(); break;
		case 5:break;
		}
		_getch();//detener la ejecucion
	} while (op != 6);
	cout << "Saliendo del Sistema!!!!!!!" << endl;
}
#endif