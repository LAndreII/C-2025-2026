#include <iostream>
#include<conio.h>

using namespace std;
#include "Util.h"
#define FIL 3
#define COL 3
#ifdef MAIN11
int main()
{
    cout << "TRABAJANDO CON LARRAYS BIDIMENSIONALES";
    cout << "Trabajando con Arrays Bidimensionales" << endl; int matriz[FIL][COL];
    cout << "---- Ingreso Matriz 3*3 Estatica ----" << endl;//*********** 
    for (int f = 0; f < FIL; f++) {
        for (int c = 0; c < COL; c++) {
            {
                cout << "Matriz[" << f << "][" << c << "]: "; cin >> matriz[f][c];
            }
        }
    }


    cout << "Ingrese los elementos de la matriz 3x3:\n";
    for (int f = 0; f < FIL; f++) {
        for (int c = 0; c < COL; c++)
        {
            cout << "Matriz[" << f << "][" << c << "]: "; cin >> matriz[f][c];
        }

    }
    cout << "\n---- Consulta Matriz 3x3 Estatica ----\n";
    int num_consulta;
    bool encontrado = false;
    cout << "Ingrese Numeroa Buscar en la Matriz: ";
    cin >> num_consulta;
    for (int f = 0; f < FIL and encontrado == false; f++) {
        for (int c = 0; c < COL and encontrado == false; c++) {
            if (matriz[f][c] == num_consulta) {
                cout << "El numero fue encontrado en la Fila: " << f << ", Columna: " << c << endl;
                encontrado = true;
                //se convierte en true si se encuentra el numero 
            }
        }
    }
    if (encontrado == false) cout << "El numero No fue encontrado" << endl;

    cout << "\n----------- ELIMINADO UNA MATRIZ DE 3X3 ESTATICA";
    //En una Matriz estatica solo existe la eliminacion logica 
    cout << "\n---- Elimando Matriz 3x3 Estatica ----\n";
    int num_eliminar;
    encontrado = false;
    cout << "Ingrese Numeroca Eliminar en la Matriz: ";
    cin >> num_eliminar;
    for (int f = 0; f < FIL and encontrado == false; f++) {
        for (int c = 0; c < COL and encontrado == false; c++) {
            if (matriz[f][c] == num_eliminar) {
                matriz[f][c] = -99; cout << "Numero Eliminado!!!!!" << endl; encontrado = true;
                //se convierte en true si se encuentra el numero 
            }
        }
    }
    if (encontrado == false)
        cout << "El numero No fue encontrado" << endl;

    cout << "\n---- Listado Matriz 3x3 Estatica ----\n";
    for (int f = 0; f < FIL; f++) {
        for (int c = 0; c < COL; c++)
            if (matriz[f][c] != -99)
                cout << "Matriz[" << f << "][" << c << "]: " << matriz[f][c] << "\t"; cout << endl;
    }


}
#endif
