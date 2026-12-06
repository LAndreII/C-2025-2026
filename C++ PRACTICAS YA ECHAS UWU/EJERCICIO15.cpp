#include <iostream>
#include "Util.h"
using namespace std;
#ifdef MAIN15
// Prototipos de funciones
void ingresar(int** matriz, int filas, int columnas);
void listar(int** matriz, int filas, int columnas);
void consultar(int** matriz, int filas, int columnas, int valor);
void eliminar(int** matriz, int filas, int columnas, int valor);
void ordenar(int** matriz, int filas, int columnas);

int main() {
    int filas = 3, columnas = 3;
    int** matriz = new int* [filas];

    for (int i = 0; i < filas; i++) {
        matriz[i] = new int[columnas];
    }

    int opcion, valor;
    do {
        cout << "\n===== MENU MANTENIMIENTO (3x3) =====\n";
        cout << "1. Ingresar datos\n";
        cout << "2. Listar datos\n";
        cout << "3. Consultar valor\n";
        cout << "4. Eliminar valor\n";
        cout << "5. Ordenar matriz\n";
        cout << "6. Salir\n";
        cout << "Elija una opcion: ";
        cin >> opcion;

        switch (opcion) {
        case 1:
            ingresar(matriz, filas, columnas);
            break;
        case 2:
            listar(matriz, filas, columnas);
            break;
        case 3:
            cout << "Ingrese el valor a consultar: ";
            cin >> valor;
            consultar(matriz, filas, columnas, valor);
            break;
        case 4:
            cout << "Ingrese el valor a eliminar: ";
            cin >> valor;
            eliminar(matriz, filas, columnas, valor);
            break;
        case 5:
            ordenar(matriz, filas, columnas);
            cout << "Matriz ordenada de menor a mayor.\n";
            break;
        }
    } while (opcion != 6);

    // Liberar memoria
    for (int i = 0; i < filas; i++) {
        delete[] matriz[i];
    }
    delete[] matriz;

    return 0;
}

// Función de ingreso
void ingresar(int** matriz, int filas, int columnas) {
    cout << "\n--- Ingreso de datos ---\n";
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++) {
            cout << "Elemento [" << i << "][" << j << "]: ";
            cin >> matriz[i][j];
        }
    }
}

// Función de listado
void listar(int** matriz, int filas, int columnas) {
    cout << "\n--- Listado de datos ---\n";
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++) {
            cout << matriz[i][j] << "\t";
        }
        cout << endl;
    }
}

// Función de consulta
void consultar(int** matriz, int filas, int columnas, int valor) {
    bool encontrado = false;
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++) {
            if (matriz[i][j] == valor) {
                cout << "Valor encontrado en posicion [" << i << "][" << j << "]\n";
                encontrado = true;
            }
        }
    }
    if (!encontrado) cout << "Valor no encontrado.\n";
}

// Función de eliminación (reemplaza por 0)
void eliminar(int** matriz, int filas, int columnas, int valor) {
    bool eliminado = false;
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++) {
            if (matriz[i][j] == valor) {
                matriz[i][j] = 0; // eliminación lógica
                eliminado = true;
            }
        }
    }
    if (eliminado)
        cout << "Valor eliminado (reemplazado por 0).\n";
    else
        cout << "Valor no encontrado.\n";
}

// Función de ordenamiento (burbuja en 2D)
void ordenar(int** matriz, int filas, int columnas) {
    int total = filas * columnas;
    int* temp = new int[total];

    // Copiar matriz a vector temporal
    int k = 0;
    for (int i = 0; i < filas; i++)
        for (int j = 0; j < columnas; j++)
            temp[k++] = matriz[i][j];

    // Ordenar con burbuja
    for (int i = 0; i < total - 1; i++) {
        for (int j = i + 1; j < total; j++) {
            if (temp[i] > temp[j]) {
                int aux = temp[i];
                temp[i] = temp[j];
                temp[j] = aux;
            }
        }
    }

    // Copiar de vuelta a la matriz
    k = 0;
    for (int i = 0; i < filas; i++)
        for (int j = 0; j < columnas; j++)
            matriz[i][j] = temp[k++];

    delete[] temp;
}
// Eliminación física
void eliminarF(int**& matriz, int& filas, int& columnas, int& total, int valor) {
    // Copiar todo en un vector
    int* temp = new int[total];
    for (int i = 0; i < total; i++) {
        temp[i] = matriz[i / columnas][i % columnas];
    }
    // Buscar y eliminar
    bool eliminado = false;
    for (int i = 0; i < total; i++) {
        if (temp[i] == valor) {
            for (int j = i; j < total - 1; j++) {
                temp[j] = temp[j + 1]; // correr a la izquierda
            }
            total--;
            eliminado = true;
            break; // solo elimina una ocurrencia
        }
    }
    if (!eliminado) {
        cout << "Valor no encontrado.\n";
        delete[] temp;
        return;
    }
    // Reconstruir la matriz con los nuevos datos
    int k = 0;
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas && k < total; j++) {
            matriz[i][j] = temp[k++];
        }
    }
    cout << "Valor eliminado fisicamente.\n";
    delete[] temp;
}
#endif