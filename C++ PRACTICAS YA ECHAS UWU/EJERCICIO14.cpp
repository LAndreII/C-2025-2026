#include <iostream>
#include "Util.h"//libreria usuario
using namespace std;
#define FIL 3
#define COL 3
#ifdef MAIN14//empieza la etiqueta
int main()
{  //defincion de una Matriz Bidimensional Dinamica
    int** matriz = new int* [FIL];
    for (int i = 0; i < FIL; i++) {
        matriz[i] = new int[COL];
    }
    cout << "Trabajando con Matrices Bidimensionales Dinamicas" << endl;
    cout << "\n--- Ingreso de datos ---\n";
    for (int i = 0; i < FIL; i++) {
        for (int j = 0; j < COL; j++) {
            cout << "Matriz [" << i << "][" << j << "]: ";
            cin >> matriz[i][j];
        }
    }
    cout << "\n--- Listado de datos ---\n";
    for (int i = 0; i < FIL; i++) {
        for (int j = 0; j < COL; j++) {
            cout << matriz[i][j] << "\t";
        }
        cout << endl;
    }
    cout << "\n--- Consulta de datos ---\n";
    int valor_consultar;
    cout << "Ingrese el valor a Consultar: "; cin >> valor_consultar;
    bool encontrado = false;//se activa cuando se encuentra el numero
    for (int i = 0; i < FIL; i++) {
        for (int j = 0; j < COL; j++) {
            if (matriz[i][j] == valor_consultar) {
                cout << "Valor encontrado en posicion [" << i << "][" << j << "]\n";
                encontrado = true;
            }
        }
    }
    if (!encontrado) //esto es igual a encontrado == false
        cout << "Valor no encontrado.\n";

    cout << "\n--- Eliminacion Logica de datos ---\n";
    bool eliminado = false;
    int valor_eliminar;
    cout << "Ingrese el valor a Eliminar Logicamente: "; cin >> valor_eliminar;
    for (int i = 0; i < FIL; i++) {
        for (int j = 0; j < COL; j++) {
            if (matriz[i][j] == valor_eliminar) {
                matriz[i][j] = -99; // eliminación lógica
                eliminado = true;//activa si lo encuentro
            }
        }
    }
    if (eliminado)//es igual a decir eliminado==true
        cout << "Valor eliminado (reemplazado por -99).\n";
    else
        cout << "Valor no encontrado.\n";
    cout << "\n--- Listado de datos ---\n";
    for (int i = 0; i < FIL; i++) {
        for (int j = 0; j < COL; j++) {
            if (matriz[i][j] != -99)
                cout << matriz[i][j] << "\t";
        }
        cout << endl;
    }


    cout << "\n--- Eliminacion Fisica de datos ---\n";
    // Copiar todo en un vector
    int total = FIL * COL;
    int* vector_temp = new int[total];
    for (int i = 0; i < total; i++) {
        vector_temp[i] = matriz[i / COL][i % COL];
    }
    // Buscar y eliminar
    bool eliminado = false;
    cout << "Ingrese el valor a Eliminar Logicamente: "; cin >> valor_eliminar;
    for (int i = 0; i < total; i++) {
        if (vector_temp[i] == valor_eliminar) {
            for (int j = i; j < total - 1; j++) {
                vector_temp[j] = vector_temp[j + 1]; // correr a la izquierda
            }
            total--;
            eliminado = true;
            break; // solo elimina una ocurrencia
        }
    }
    if (!eliminado) {//si NO encuentro el valor elimino el vector_temp
        cout << "Valor no encontrado.\n";
        delete[] vector_temp;//eliminacion del vector
        // return;
    }
    // Reconstruir la matriz con los nuevos datos copiados el vector
    int k = 0;
    for (int i = 0; i < FIL; i++) {
        for (int j = 0; j < COL && k < total; j++) {
            matriz[i][j] = vector_temp[k++];//copia de la matriz al vector
        }
    }
    cout << "Valor eliminado fisicamente.\n";
    delete[] vector_temp;


}
#endif