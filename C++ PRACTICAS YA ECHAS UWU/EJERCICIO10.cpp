#include <iostream>
#include <conio.h>
#include "Util.h"
using namespace std;
#define FIL 3
#define COL 3
#ifdef MAIN10
int matriz[FIL][COL];
int main() {

	cout << "---- Ingreso Matriz 3*3 Estatica ----" << endl;
	cout << "Ingrese los elementos de la matriz 3x3:\n";//***********
	for (int f = 0; f < FIL; f++) {
		for (int c = 0; c < COL; c++) {
			cout << "Matriz[" << f << "][" << c << "]: ";
			cin >> matriz[f][c];
		}
	}

	cout << "\n---- Listado Matriz 3x3 Estatica ----\n";
	for (int f = 0; f < FIL; f++) {
		for (int c = 0; c < COL; c++)
			if (matriz[f][c] != -99)
				cout << "Matriz[" << f << "][" << c << "]: " << matriz[f][c] << "\t";
		cout << endl;
		cout << "\n---- Listado Matriz 3x3 Estatica ----\n";
		for (int f = 0; f < FIL; f++) {
			for (int c = 0; c < COL; c++)
				if (matriz[f][c] != -99)
					cout << "Matriz[" << f << "][" << c << "]: " << matriz[f][c] << "\t";
			cout << endl;
		}


	}
}
#endif // !
