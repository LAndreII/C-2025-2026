#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>

#ifdef MAIN12


using namespace std;

struct Jugador {
    string nombre;
    int edad;
};

void mostrarMenu();
char** generarTablero(int filas, int columnas);
void mostrarTablero(char** matriz, int filas, int columnas);
void registrarJugador(Jugador& j);
void liberarMemoria(char** matriz, int filas);

int main() {
    srand(time(NULL)); // Usamos time(NULL) clásico

    int opcion;
    int filas = 0, columnas = 0;

    char** matrizPupiletras = NULL;

    Jugador jugadorActual;
    jugadorActual.nombre = "Anonimo";
    jugadorActual.edad = 0;

    do {
        mostrarMenu();
        cin >> opcion;

        switch (opcion) {
        case 1:
            cout << "\nNumero de filas: "; cin >> filas;
            cout << "Numero de columnas: "; cin >> columnas;

            // Si ya existía, liberamos
            if (matrizPupiletras != NULL) {
                liberarMemoria(matrizPupiletras, filas);
            }

            matrizPupiletras = generarTablero(filas, columnas);
            break;

        case 2:
            if (matrizPupiletras != NULL) {
                mostrarTablero(matrizPupiletras, filas, columnas);
            }
            else {
                cout << "\nPrimero cree el tablero (opcion 1).";
            }
            break;

        case 3:
            registrarJugador(jugadorActual);
            break;

        case 4:
            if (matrizPupiletras != NULL) liberarMemoria(matrizPupiletras, filas);
            break;
        }
    } while (opcion != 0);

    return 0;
}


void mostrarMenu() {
    cout << "\n\n========= SOPA DE LETRAS =========" << endl;
    cout << "1. Crear tablero" << endl;
    cout << "2. Mostrar tablero" << endl;
    cout << "3. Registrar jugador" << endl;
    cout << "4. Salir" << endl;
    cout << "Opcion: ";
}

char** generarTablero(int filas, int columnas) {
    char** matriz = new char* [filas];
    for (int i = 0; i < filas; i++) {
        matriz[i] = new char[columnas];
        for (int j = 0; j < columnas; j++) {
            matriz[i][j] = 'A' + (rand() % 26);
        }
    }
    return matriz;
}

void mostrarTablero(char** matriz, int filas, int columnas) {
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++) {
            cout << matriz[i][j] << " ";
        }
        cout << endl;
    }
}

void registrarJugador(Jugador& j) {
    cout << "\nNombre: "; cin >> j.nombre;
    int edad;
    do
    {
        cout << "Edad: " << endl; cin >> edad;
        if (11 < edad || 65 > edad) {
            cout << "Edad ingresada correctamente" << endl;
            j.edad = edad;
        }
        else
        {
            cout << "edad ingresada invalidad vuelva intentarlo" << endl;
        }
    } while (11 > edad || 65 < edad);
}

void liberarMemoria(char** matriz, int filas) {
    for (int i = 0; i < filas; i++) delete[] matriz[i];
    delete[] matriz;
}
#endif // MAIN12