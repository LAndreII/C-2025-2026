#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
using namespace std;
#ifdef MAIN18


struct Jugador {
    string id;
    string nombre;
    int edad;
    int puntaje;
    int partidas;
    int tiempo;
};

struct Palabra {
    string texto;
    bool encontrada;
};

void mostrarPresentacion();
void mostrarMenu();
bool validarEntradaUsuario(string entrada);
void registrarJugador(Jugador*& jugadores, int& numJugadores);
void configurarDificultad(int& filas, int& columnas);
void crearTablero(char**& tablero, int filas, int columnas);
void limpiarTablero(char** tablero, int filas, int columnas);
void llenarEspaciosVacios(char** tablero, int filas, int columnas);
void mostrarTablero(char** tablero, int filas, int columnas);
void registrarPalabra(Palabra*& palabras, int& numPalabras);
void cargarPalabrasArchivo(Palabra*& palabras, int& numPalabras);
void guardarPartida(Jugador* jugadores, int numJugadores, string dificultad);
void liberarMemoria(char**& tablero, int filas, Jugador*& jugadores, Palabra*& palabras, int numJugadores, int numPalabras);

bool validarLimitesMatriz(int fila, int columna, int maxFilas, int maxCol);
bool insertarHorizontal(char** tablero, int filas, int columnas, string palabra);
void buscarPalabra(char** tablero, int filas, int columnas, Palabra* palabras, int numPalabras);

int main() {
    char** tablero;
    int filas = 0, columnas = 0;

    Jugador* listaJugadores;
    int numJugadores = 0;

    Palabra* listaPalabras;
    int numPalabras = 0;

    int opcion = 0;
    string dificultadActual = "NO DEFINIDA";

    mostrarPresentacion();

    do {
        mostrarMenu();
        cin >> opcion;
        cin.ignore();

        if (opcion == 1) {
            registrarJugador(listaJugadores, numJugadores);

        }
        else if (opcion == 2) {
            configurarDificultad(filas, columnas);
            if (filas > 0 && columnas > 0) {
                if (filas == 10) dificultadActual = "NORMAL";
                else if (filas == 15) dificultadActual = "DIFICIL";
                else if (filas == 20) dificultadActual = "EXPERTO";

                crearTablero(tablero, filas, columnas);

                for (int i = 0; i < numPalabras; i++) {
                    insertarHorizontal(tablero, filas, columnas, listaPalabras[i].texto);
                }
                llenarEspaciosVacios(tablero, filas, columnas);
                cout << "Tablero generado exitosamente.\n";
            }

        }
        else if (opcion == 3) {
            if (filas > 0) {
                mostrarTablero(tablero, filas, columnas);
            }
            else {
                cout << "Primero debe crear el tablero (Opcion 2).\n";
            }

        }
        else if (opcion == 4) {
            registrarPalabra(listaPalabras, numPalabras);

        }
        else if (opcion == 5) {
            cargarPalabrasArchivo(listaPalabras, numPalabras);

        }
        else if (opcion == 6) {
            if (filas > 0 && numPalabras > 0) {
                buscarPalabra(tablero, filas, columnas, listaPalabras, numPalabras);
            }
            else {
                cout << "Asegurese de tener un tablero creado y palabras registradas.\n";
            }

        }
        else if (opcion == 7) {
            cout << "--- PALABRAS REGISTRADAS ---\n";
            for (int i = 0; i < numPalabras; i++) {
                cout << "- " << listaPalabras[i].texto
                    << " [" << (listaPalabras[i].encontrada ? "ENCONTRADA" : "PENDIENTE") << "]\n";
            }

        }
        else if (opcion == 9) {
            guardarPartida(listaJugadores, numJugadores, dificultadActual);

        }
        else if (opcion == 0) {
            cout << "Saliendo de la aplicación\n";

        }
        else {
            cout << "Opcion no valida.\n";
        }

    } while (opcion != 0);

    liberarMemoria(tablero, filas, listaJugadores, listaPalabras, numJugadores, numPalabras);

    return 0;
}

void mostrarPresentacion() {
    cout << "--------------------------------------------------------\n";
    cout << "      UNIVERSIDAD PERUANA DE CIENCIAS APLICADAS (UPC)   \n";
    cout << "          INGENIERIA DE SISTEMAS DE INFORMACION         \n";
    cout << "--------------------------------------------------------\n";
    cout << "   PROYECTO: SISTEMA INTELIGENTE DE SOPA DE LETRAS      \n";
    cout << "   AUTORES: - Contreras Gonzales Diego Danilo (U20251J032)\n";
    cout << "            - Campos Campos Patryht Jeymi (U20251K406)\n";
    cout << "            - Flores Espinoza Rafael Matias (U202523215)\n";
    cout << "            - Calixto Cherrepano Aaron Andre (U20251K871)\n";
    cout << "            - Tello Quispe Fredy Adriano (U202523743)\n";
    cout << "--------------------------------------------------------\n";
    cout << "Presione cualquier tecla para continuar";
    cin.get();
}

void mostrarMenu() {
    cout << "----- SOPA DE LETRAS ------\n";
    cout << "1. Crear Jugador\n";
    cout << "2. Crear tablero\n";
    cout << "3. Mostrar tablero\n";
    cout << "4. Registrar palabras\n";
    cout << "5. Cargar palabras desde archivo\n";
    cout << "6. Buscar palabra\n";
    cout << "7. Mostrar estado de palabras\n";
    cout << "9. Guardar partida\n";
    cout << "0. Salir\n";
    cout << "Seleccione una opcion: ";
}

bool validarEntradaUsuario(string entrada) {
    if (entrada.length() != 13) return false;
    for (int i = 0; i < entrada.length(); i++) {
        if (entrada[i] < '0' || entrada[i] > '9') {
            return false;
        }
    }
    return true;
}

void registrarJugador(Jugador*& jugadores, int& numJugadores) {
    string idTemp, nombreTemp;
    int edadTemp;

    cout << "--- REGISTRAR JUGADOR ---\n";
    do {
        cout << "Ingrese ID del jugador (13 digitos): ";
        getline(cin, idTemp);
        if (!validarEntradaUsuario(idTemp)) {
            cout << "El ID debe contener exactamente 13 digitos numericos.\n";
        }
    } while (!validarEntradaUsuario(idTemp));

    cout << "Ingrese Nombre: ";
    getline(cin, nombreTemp);
    if (nombreTemp.empty()) nombreTemp = "Desconocido";

    cout << "Ingrese Edad: ";
    cin >> edadTemp;

    Jugador* temp = new Jugador[numJugadores + 1];
    for (int i = 0; i < numJugadores; i++) {
        temp[i] = jugadores[i];
    }
    temp[numJugadores].id = idTemp;
    temp[numJugadores].nombre = nombreTemp;
    temp[numJugadores].edad = edadTemp;
    temp[numJugadores].puntaje = 0;
    temp[numJugadores].partidas = 0;
    temp[numJugadores].tiempo = 0;

    if (numJugadores > 0) {
        delete[] jugadores;
    }
    jugadores = temp;
    numJugadores++;

    cout << "Jugador registrado con exito.\n";
}

void configurarDificultad(int& filas, int& columnas) {
    string dificultad;
    bool valido = false;

    do {
        cout << "Seleccione dificultad (NORMAL / DIFICIL / EXPERTO): ";
        getline(cin, dificultad);

        if (dificultad == "NORMAL") { filas = 10; columnas = 10; valido = true; }
        else if (dificultad == "DIFICIL") { filas = 15; columnas = 15; valido = true; }
        else if (dificultad == "EXPERTO") { filas = 20; columnas = 20; valido = true; }
        else {
            cout << "Volver a intentar, seleccione de forma correcta la dificultad.\n";
        }
    } while (!valido);
}

void crearTablero(char**& tablero, int filas, int columnas) {
    tablero = new char* [filas];
    for (int i = 0; i < filas; i++) {
        tablero[i] = new char[columnas];
    }
    limpiarTablero(tablero, filas, columnas);
}

void limpiarTablero(char** tablero, int filas, int columnas) {
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++) {
            *(*(tablero + i) + j) = ' ';
        }
    }
}

void llenarEspaciosVacios(char** tablero, int filas, int columnas) {
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++) {
            if (*(*(tablero + i) + j) == ' ') {
                *(*(tablero + i) + j) = 'A' + (rand() % 26);
            }
        }
    }
}

void mostrarTablero(char** tablero, int filas, int columnas) {
    cout << "----------- TABLERO ACTUAL -----------\n";
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++) {
            cout << *(*(tablero + i) + j) << " ";
        }
        cout << endl;
    }
}

bool validarLimitesMatriz(int fila, int columna, int maxFilas, int maxCol) {
    return (fila >= 0 && fila < maxFilas && columna >= 0 && columna < maxCol);
}

bool insertarHorizontal(char** tablero, int filas, int columnas, string palabra) {
    int len = palabra.length();
    int f = rand() % filas;
    int c = rand() % (columnas - len + 1);

    for (int i = 0; i < len; i++) {
        if (tablero[f][c + i] != ' ' && tablero[f][c + i] != palabra[i]) {
            return false;
        }
    }
    for (int i = 0; i < len; i++) {
        tablero[f][c + i] = palabra[i];
    }
    return true;
}

void registrarPalabra(Palabra*& palabras, int& numPalabras) {
    int cantidad;
    cout << "\nCuantas palabras desea registrar?: ";
    cin >> cantidad;
    cin.ignore();

    Palabra* temp = new Palabra[numPalabras + cantidad];
    for (int i = 0; i < numPalabras; i++) {
        temp[i] = palabras[i];
    }

    for (int i = 0; i < cantidad; i++) {
        cout << "Ingrese palabra " << (i + 1) << ": ";
        getline(cin, temp[numPalabras + i].texto);

        for (int j = 0; j < temp[numPalabras + i].texto.length(); j++) {
            temp[numPalabras + i].texto[j] = toupper(temp[numPalabras + i].texto[j]);
        }
        temp[numPalabras + i].encontrada = false;
    }

    if (numPalabras > 0) {
        delete[] palabras;
    }
    palabras = temp;
    numPalabras += cantidad;
}

void cargarPalabrasArchivo(Palabra*& palabras, int& numPalabras) {
    ifstream archivo("palabras.txt");
    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo palabras txt.\n";
        return;
    }

    string palabraLeida;
    while (archivo >> palabraLeida) {
        Palabra* temp = new Palabra[numPalabras + 1];
        for (int i = 0; i < numPalabras; i++) temp[i] = palabras[i];

        for (int j = 0; j < palabraLeida.length(); j++) {
            palabraLeida[j] = toupper(palabraLeida[j]);
        }

        temp[numPalabras].texto = palabraLeida;
        temp[numPalabras].encontrada = false;

        if (numPalabras > 0) {
            delete[] palabras;
        }
        palabras = temp;
        numPalabras++;
    }
    archivo.close();
    cout << "Palabras cargadas desde archivo exitosamente.\n";
}

void buscarPalabra(char** tablero, int filas, int columnas, Palabra* palabras, int numPalabras) {
    string palabraBuscada;
    cout << "\nIngrese palabra a buscar: ";
    getline(cin, palabraBuscada);

    for (int j = 0; j < palabraBuscada.length(); j++) {
        palabraBuscada[j] = toupper(palabraBuscada[j]);
    }

    bool hallada = false;
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j <= columnas - palabraBuscada.length(); j++) {
            bool coincide = true;
            for (int k = 0; k < palabraBuscada.length(); k++) {
                if (tablero[i][j + k] != palabraBuscada[k]) {
                    coincide = false;
                    break;
                }
            }
            if (coincide) {
                cout << "Palabra encontrada\n";
                cout << "Inicio: (" << i << "," << j << ")\n";
                cout << "Fin: (" << i << "," << j + palabraBuscada.length() - 1 << ")\n";
                hallada = true;

                for (int p = 0; p < numPalabras; p++) {
                    if (palabras[p].texto == palabraBuscada) {
                        palabras[p].encontrada = true;
                    }
                }
                return;
            }
        }
    }

    if (!hallada) cout << "La palabra no se encuentra en el tablero o es incorrecta.\n";
}

void guardarPartida(Jugador* jugadores, int numJugadores, string dificultad) {
    ofstream archivo("historial.txt", ios::app);
    if (archivo.is_open()) {
        for (int i = 0; i < numJugadores; i++) {
            archivo << jugadores[i].nombre << "|"
                << jugadores[i].puntaje << " puntos|"
                << dificultad << endl;
        }
        archivo.close();
        cout << "Partida guardada en historial.txt con exito.\n";
    }
    else {
        cout << "Error al guardar la partida.\n";
    }
}

void liberarMemoria(char**& tablero, int filas, Jugador*& jugadores, Palabra*& palabras, int numJugadores, int numPalabras) {
    if (filas > 0) {
        for (int i = 0; i < filas; i++) {
            delete[] tablero[i];
        }
        delete[] tablero;
    }
    if (numJugadores > 0) {
        delete[] jugadores;
    }
    if (numPalabras > 0) {
        delete[] palabras;
    }
}
#endif // MAIN18