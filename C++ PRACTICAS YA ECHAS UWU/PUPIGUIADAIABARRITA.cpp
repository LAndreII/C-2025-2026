#include <iostream>   // Para entrada y salida estándar (cin, cout)[cite: 1]
#include <fstream>    // Para el manejo de archivos (palabras, jugadores, historial, tablero)[cite: 1, 2]
#include <string>     // Para el manejo de cadenas de texto (string)[cite: 1]
#include <cstdlib>    // Para rand(), srand() y system()[cite: 1]
#include <ctime>      // Para inicializar el rand y calcular el tiempo de juego[cite: 1, 2]
#include <windows.h>  // Para usar colores en la consola de Windows (resaltado azul)[cite: 1, 2]
#include <cctype>     // Para el uso seguro de toupper()

using namespace std;


struct Palabra {
	string texto;
	int filaInicio;
	int colInicio;
	int filaFin;
	int colFin;
	int orientacion;
	bool encontrada;
};


struct Jugador {
	string nombre;
	int edad;
	int puntaje;
	int palabrasEncontradas;
	int partidas;
};


void limpiarPantalla() {
	system("cls");
}

void crearTablero(char**& celdas, int filas, int columnas) {
	celdas = new char* [filas];

	for (int i = 0; i < filas; i++) {
		celdas[i] = new char[columnas];
	}

	for (int i = 0; i < filas; i++) {
		for (int j = 0; j < columnas; j++) {
			celdas[i][j] = '-';
		}
	}
}

void liberarTablero(char**& celdas, int& filas, int& columnas) {
	if (celdas != NULL) {
		for (int i = 0; i < filas; i++) {
			delete[] celdas[i];
		}
		delete[] celdas;
		celdas = NULL;
	}
	filas = 0;
	columnas = 0;
}

void llenarLetrasAleatorias(char** celdas, int filas, int columnas) {
	// Banco de datos unidimensional explícito
	char letras[26] = {
		'A','B','C','D','E','F','G',
		'H','I','J','K','L','M',
		'N','O','P','Q','R','S',
		'T','U','V','W','X','Y','Z'
	};

	for (int i = 0; i < filas; i++) {
		for (int j = 0; j < columnas; j++) {
			// Solo llenamos donde existan posiciones vacías (guiones)
			if (celdas[i][j] == '-') {
				int posicion = rand() % 26;
				celdas[i][j] = letras[posicion];
			}
		}
	}
}


void mostrarTablero(char** celdas, int filas, int columnas, Palabra palabras[], int cantidadPalabras) {
	// Obtener el manejador de la consola de Windows para cambiar los colores
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

	cout << "\n   ";
	// Mostrar números de las columnas
	for (int j = 0; j < columnas; j++) {
		cout << j << (j < 10 ? "  " : " ");
	}
	cout << endl;

	// Mostrar tablero
	for (int i = 0; i < filas; i++) {
		cout << i << (i < 10 ? "  " : " ");
		for (int j = 0; j < columnas; j++) {

			// Verificar si esta coordenada pertenece a alguna palabra ya encontrada
			bool celdaEncontrada = false;
			for (int p = 0; p < cantidadPalabras; p++) {
				if (palabras[p].encontrada) {
					// Si es horizontal
					if (palabras[p].orientacion == 0) {
						if (i == palabras[p].filaInicio && j >= palabras[p].colInicio && j <= palabras[p].colFin) {
							celdaEncontrada = true;
							break;
						}
					}
					// Si es vertical
					else if (palabras[p].orientacion == 1) {
						if (j == palabras[p].colInicio && i >= palabras[p].filaInicio && i <= palabras[p].filaFin) {
							celdaEncontrada = true;
							break;
						}
					}
				}
			}

			// Si la celda pertenece a una palabra encontrada, se pinta en azul (código color 9 o 11)
			if (celdaEncontrada) {
				SetConsoleTextAttribute(hConsole, 11);
				cout << celdas[i][j] << "  ";
				SetConsoleTextAttribute(hConsole, 7);
			}
			else {
				cout << celdas[i][j] << "  ";
			}
		}
		cout << endl;
	}
}


void configurarTablero(int& filas, int& columnas) {
	int opcion;
	cout << "\n======================================" << endl;
	cout << "        CREACION DE TABLERO           " << endl;
	cout << "======================================" << endl;
	cout << "1. Dificultad predefinida (Facil, Normal, Dificil)" << endl;
	cout << "2. Personalizado (Ingresar dimensiones)" << endl;
	cout << "Seleccione una opcion: ";
	cin >> opcion;

	if (opcion == 1) {
		// Lógica de tus niveles originales
		int subOpcion;
		cout << "1. Facil (10x10), 2. Normal (15x15), 3. Dificil (20x20): ";
		cin >> subOpcion;
		if (subOpcion == 1) { filas = 10; columnas = 10; }
		else if (subOpcion == 2) { filas = 15; columnas = 15; }
		else { filas = 20; columnas = 20; }
	}
	else {
		// Lógica de tablero personalizado con validación mínima 5x5
		do {
			cout << "Ingrese numero de filas (minimo 5): ";
			cin >> filas;
			cout << "Ingrese numero de columnas (minimo 5): ";
			cin >> columnas;
			if (filas < 5 || columnas < 5) {
				cout << "Error: El minimo permitido es 5x5. Intente de nuevo." << endl;
			}
		} while (filas < 5 || columnas < 5);
	}
}


int registrarPalabras(Palabra palabras[], int maxPalabras, int filas, int columnas) {


	int cantidad;
	int limiteLetras;
	int topePalabras;

	// 1. Determinar el límite de letras por palabra según la dimensión menor
	if (filas < columnas) {
		limiteLetras = filas;
	}
	else {
		limiteLetras = columnas;
	}

	// 2. Establecer el tope máximo de palabras permitidas (máximo absoluto de 20)
	if (filas <= 10 && columnas <= 10) {
		topePalabras = 6;
	}
	else if (filas <= 15 && columnas <= 15) {
		topePalabras = 12;
	}
	else {
		topePalabras = 20;
	}

	if (topePalabras < 1) {
		topePalabras = 1;
	}

	// En caso de recibir un maxPalabras menor por parámetro, nos protegemos
	if (topePalabras > maxPalabras) {
		topePalabras = maxPalabras;
	}

	cout << "\nCantidad de palabras a registrar (Minimo 1 - Maximo " << topePalabras << "): ";
	cin >> cantidad;

	// Validar que la cantidad esté dentro del rango permitido
	while (cin.fail() || cantidad < 1 || cantidad > topePalabras) {
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Cantidad invalida para este tamano de tablero. Intente nuevamente: ";
		cin >> cantidad;
	}

	// 3. Captura y validación individual de cada palabra
	for (int i = 0; i < cantidad; i++) {
		bool valida = false;
		while (!valida) {

			cout << "Ingrese la palabra " << i + 1 << ": ";
			cin >> palabras[i].texto;

			// Convertir a mayúsculas usando la función estándar de forma segura
			for (size_t j = 0; j < palabras[i].texto.length(); j++) {
				palabras[i].texto[j] = toupper(palabras[i].texto[j]);
			}

			// Validar longitud de la palabra
			if (palabras[i].texto.length() > (size_t)limiteLetras) {
				cout << "La palabra supera el tamano permitido (" << limiteLetras << " letras)." << endl;
				continue;
			}
			valida = true;

			// Verificar que no esté repetida
			for (int j = 0; j < i; j++) {
				if (palabras[j].texto == palabras[i].texto) {
					cout << "Esa palabra ya fue ingresada." << endl;
					valida = false;
					break;
				}
			}

			if (valida) {
				palabras[i].encontrada = false;
			}
		}
	}
	return cantidad;
}

bool insertarPalabra(char** celdas, int filas, int columnas, Palabra& palabra) {

	int largo = palabra.texto.length();
	int orientacion;
	int intentos = 0;

	while (intentos < 100) {
		orientacion = rand() % 2; // 0 = Horizontal, 1 = Vertical
		if (orientacion == 0) {

			int fila = rand() % filas;
			int columna = rand() % (columnas - largo + 1);
			bool libre = true;

			for (int i = 0; i < largo; i++) {
				if (celdas[fila][columna + i] != '-') {
					libre = false;
				}
			}

			if (libre) {
				for (int i = 0; i < largo; i++) {
					celdas[fila][columna + i] = palabra.texto[i];
				}
				palabra.filaInicio = fila;
				palabra.colInicio = columna;
				palabra.filaFin = fila;
				palabra.colFin = columna + largo - 1;
				palabra.orientacion = 0;
				return true;
			}
		}
		else {

			int fila = rand() % (filas - largo + 1);
			int columna = rand() % columnas;
			bool libre = true;

			for (int i = 0; i < largo; i++) {
				if (celdas[fila + i][columna] != '-') {
					libre = false;
				}
			}

			if (libre) {
				for (int i = 0; i < largo; i++) {
					celdas[fila + i][columna] = palabra.texto[i];
				}
				palabra.filaInicio = fila;
				palabra.colInicio = columna;
				palabra.filaFin = fila + largo - 1;
				palabra.colFin = columna;
				palabra.orientacion = 1;
				return true;
			}
		}
		intentos++;

	}
	return false;
}

int buscarPalabra(Palabra palabras[], int cantidad, string palabraIngresada, int fila, int columna) {

	// Convertir la palabra a mayúsculas usando la función estándar de forma segura
	for (size_t i = 0; i < palabraIngresada.length(); i++) {
		palabraIngresada[i] = toupper(palabraIngresada[i]);
	}

	for (int i = 0; i < cantidad; i++) {
		if (!palabras[i].encontrada &&
			palabras[i].texto == palabraIngresada &&
			palabras[i].filaInicio == fila &&
			palabras[i].colInicio == columna) {
			return i;
		}
	}
	return -1;
}

void guardarPalabrasArchivo(Palabra palabras[], int cantidad) {
	// 1. Validar si el archivo ya existe intentando abrirlo en modo lectura[cite: 1]
	ifstream verificarArchivo("palabras.txt");

	if (!verificarArchivo.is_open()) {
		cout << "\nEl archivo 'palabras.txt' no existe. Creando archivo nuevo..." << endl;
	}
	else {
		verificarArchivo.close();
	}

	// 2. Abrir el archivo en modo "ios::app" para AÑADIR al final sin borrar lo anterior[cite: 1]
	ofstream archivo("palabras.txt", ios::app);

	if (archivo.is_open()) {
		for (int i = 0; i < cantidad; i++) {
			archivo << palabras[i].texto << endl;
		}
		archivo.close();
		cout << "Palabras agregadas correctamente al archivo." << endl;
	}
	else {
		cout << "Error critico: No se pudo abrir ni escribir en 'palabras.txt'." << endl;
	}
}

int cargarRandom4Palabras(Palabra palabras[], int maxPalabras) {
	ifstream archivo("palabras.txt");
	if (!archivo.is_open()) {
		cout << "\nNo hay palabras guardadas." << endl;
		return 0;
	}

	// 1. Contar cuántas palabras hay en total en el archivo
	string temp;
	int totalEnArchivo = 0;
	while (archivo >> temp) {
		totalEnArchivo++;
	}
	archivo.close();

	if (totalEnArchivo == 0) return 0;

	// 2. Volver a abrir para leer las palabras en un arreglo temporal
	archivo.open("palabras.txt");
	string* todasLasPalabras = new string[totalEnArchivo];
	for (int i = 0; i < totalEnArchivo; i++) {
		archivo >> todasLasPalabras[i];
	}
	archivo.close();

	// 3. Seleccionar hasta 4 palabras aleatorias únicas
	int cantidad = (totalEnArchivo < 4) ? totalEnArchivo : 4;

	// Usamos un pequeño truco: mezclamos los índices para no repetir palabras
	int* indices = new int[totalEnArchivo];
	for (int i = 0; i < totalEnArchivo; i++) indices[i] = i;

	// Mezclamos el arreglo de índices (Algoritmo de Fisher-Yates básico)
	for (int i = 0; i < totalEnArchivo; i++) {
		int r = rand() % totalEnArchivo;
		int aux = indices[i];
		indices[i] = indices[r];
		indices[r] = aux;
	}

	// 4. Asignar las 4 palabras elegidas al arreglo del juego
	for (int i = 0; i < cantidad; i++) {
		palabras[i].texto = todasLasPalabras[indices[i]];
		for (size_t j = 0; j < palabras[i].texto.length(); j++) {
			palabras[i].texto[j] = toupper(palabras[i].texto[j]);
		}
		palabras[i].encontrada = false;
	}

	// Limpiar memoria dinámica
	delete[] todasLasPalabras;
	delete[] indices;

	cout << "\nSe han cargado " << cantidad << " palabras aleatorias del archivo." << endl;
	return cantidad;
}



void guardarJugadorArchivo(Jugador jugador) {
	// 1. Validar si el archivo ya existe intentando abrirlo en modo lectura
	ifstream verificarArchivo("jugadores.txt");

	if (!verificarArchivo.is_open()) {
		cout << "\nEl archivo 'jugadores.txt' no existe. Creando archivo nuevo..." << endl;
	}
	else {
		verificarArchivo.close(); // Si existía, lo cerramos de inmediato
	}

	// 2. Abrir el archivo en modo "ios::app" para AÑADIR al final (lo crea automáticamente si no existe)
	ofstream archivo("jugadores.txt", ios::app);
	if (archivo.is_open()) {
		// Registramos los datos en formato separado por tuberías '|'[cite: 1]
		archivo << jugador.nombre << "|";
		archivo << jugador.edad << "|"; // Campo nuevo de la versión avanzada[cite: 2]
		archivo << jugador.puntaje << "|";
		archivo << jugador.palabrasEncontradas << "|";
		archivo << jugador.partidas << endl;

		archivo.close();
		cout << "Jugador guardado correctamente." << endl;
	}
	else {
		cout << "\nError critico: No se pudo abrir ni escribir en 'jugadores.txt'." << endl;
	}
}


void guardarHistorial(string nombreJugador, int puntaje, int palabrasEncontradas, int filas, int columnas) {
	ifstream verificarArchivo("historial.txt");
	if (!verificarArchivo.is_open()) {
		cout << "\nEl archivo 'historial.txt' no existe. Creando archivo nuevo..." << endl;
	}
	else {
		verificarArchivo.close();
	}

	ofstream archivo("historial.txt", ios::app);
	if (archivo.is_open()) {
		archivo << nombreJugador << "|";
		archivo << puntaje << "|";
		archivo << palabrasEncontradas << "|";
		archivo << filas << "x" << columnas << endl;

		archivo.close();
		cout << "Partida registrada en el historial correctamente." << endl;
	}
	else {
		cout << "\nError critico: No se pudo abrir ni escribir en 'historial.txt'." << endl;
	}
}
void mostrarHistorial() {
	ifstream archivo("historial.txt");
	if (!archivo.is_open()) {
		cout << "\nNo hay historial disponible o el archivo 'historial.txt' no existe." << endl;
		return;
	}

	string nombre, puntaje, encontradas, dimensiones;

	cout << "\n=================== HISTORIAL DE PARTIDAS ===================" << endl;
	cout << "Jugador\t\tPuntaje\tPalabras\tTablero" << endl;
	cout << "-------------------------------------------------------------" << endl;

	while (getline(archivo, nombre, '|') &&
		getline(archivo, puntaje, '|') &&
		getline(archivo, encontradas, '|') &&
		getline(archivo, dimensiones)) {

		cout << nombre << "\t\t"
			<< puntaje << "\t"
			<< encontradas << "\t\t"
			<< dimensiones << endl;
	}

	cout << "=============================================================" << endl;
	archivo.close();
}
void jugarPartida(char** celdas, int filas, int columnas, Palabra palabras[], int cantidadPalabras, Jugador& jugador) {
	int encontradasEnPartida = 0;
	int puntajeEnPartida = 0;
	string palabraIngresada;
	int filaIn, colIn;

	jugador.partidas++;

	cout << "\n--- QUE COMIENCE EL JUEGO, " << jugador.nombre << " ---" << endl;

	while (encontradasEnPartida < cantidadPalabras) {
		system("cls");

		cout << "Jugador: " << jugador.nombre << " | Edad: " << jugador.edad << endl;
		cout << "Palabras encontradas: " << encontradasEnPartida << " / " << cantidadPalabras << endl;
		cout << "Puntaje actual: " << puntajeEnPartida << "\n" << endl;

		mostrarTablero(celdas, filas, columnas, palabras, cantidadPalabras);

		cout << "\nPalabras por buscar:" << endl;
		for (int i = 0; i < cantidadPalabras; i++) {
			if (palabras[i].encontrada) {
				cout << "[ENCONTRADA] ";
			}
			cout << palabras[i].texto << "  ";
		}
		cout << "\n\n(Escribe 'SALIR' en la palabra si deseas abandonar la partida)\n" << endl;

		cout << "Ingrese la palabra que encontro: ";
		cin >> palabraIngresada;

		for (size_t i = 0; i < palabraIngresada.length(); i++) {
			palabraIngresada[i] = toupper(palabraIngresada[i]);
		}

		if (palabraIngresada == "SALIR") {
			cout << "\nHas abandonado la partida." << endl;
			system("pause");
			break;
		}

		cout << "Ingrese la fila de inicio (0 a " << filas - 1 << "): ";
		cin >> filaIn;
		cout << "Ingrese la columna de inicio (0 a " << columnas - 1 << "): ";
		cin >> colIn;

		int indice = buscarPalabra(palabras, cantidadPalabras, palabraIngresada, filaIn, colIn);

		if (indice != -1) {
			cout << "\n¡Excelente! Encontraste la palabra: " << palabras[indice].texto << endl;
			palabras[indice].encontrada = true;
			encontradasEnPartida++;
			puntajeEnPartida += 10;
			system("pause");
		}
		else {
			cout << "\nPalabra o coordenadas incorrectas. Intenta de nuevo." << endl;
			system("pause");
		}
	}

	jugador.puntaje += puntajeEnPartida;
	jugador.palabrasEncontradas += encontradasEnPartida;

	cout << "\n=========================================" << endl;
	cout << "¡PARTIDA FINALIZADA!" << endl;
	cout << "Palabras encontradas: " << encontradasEnPartida << endl;
	cout << "Puntaje obtenido: " << puntajeEnPartida << endl;
	cout << "=========================================" << endl;
	system("pause");

	guardarJugadorArchivo(jugador);
	guardarHistorial(jugador.nombre, puntajeEnPartida, encontradasEnPartida, filas, columnas);
}

int cargarMaximo4Palabras(Palabra palabras[], int maxPalabras) {
	ifstream archivo("palabras.txt");
	if (!archivo.is_open()) {
		cout << "\nNo hay palabras guardadas en el archivo." << endl;
		return 0;
	}

	int cantidad = 0;
	while (cantidad < 4 && cantidad < maxPalabras && archivo >> palabras[cantidad].texto) {
		for (size_t i = 0; i < palabras[cantidad].texto.length(); i++) {
			palabras[cantidad].texto[i] = toupper(palabras[cantidad].texto[i]);
		}
		palabras[cantidad].encontrada = false;
		cantidad++;
	}
	archivo.close();
	cout << "\nSe han cargado " << cantidad << " palabras del archivo." << endl;
	return cantidad;
}


int main() {
	// Inicializar la semilla para los números aleatorios (importante para insertarPalabra y llenarLetrasAleatorias)
	srand((unsigned int)time(0));


	// Variables principales de la sesión
	Jugador jugadorActual = { "Desconocido", 0, 0, 0, 0 };
	Palabra* listaPalabras = NULL;
	int capacidadPalabras = 0;

	int filasTablero = 0;
	int columnasTablero = 0;
	char** tableroCeldas = NULL;
	bool tableroGenerado = false; // Bandera para saber si ya se llenaron las letras aleatorias

	int opcionMenu = -1;

	do {
		limpiarPantalla();

		cout << "=======================================================" << endl;
		cout << "           SISTEMA DE SOPA DE LETRAS - MENU            " << endl;
		cout << "=======================================================" << endl;
		cout << "1. Crear tablero" << endl;
		cout << "2. Mostrar tablero" << endl;
		cout << "3. Registrar palabras" << endl;
		cout << "4. Cargar palabras desde archivo" << endl;
		cout << "5. Registrar jugador" << endl;
		cout << "6. Buscar palabra (Jugar)" << endl;
		cout << "7. Mostrar palabras encontradas" << endl;
		cout << "8. Mostrar ranking (Historial)" << endl;
		cout << "9. Guardar partida" << endl;
		cout << "10. Cargar partida" << endl;
		cout << "0. Salir" << endl;
		cout << "=======================================================" << endl;
		cout << "Jugador: " << jugadorActual.nombre << " | Puntaje: " << jugadorActual.puntaje << endl;
		if (tableroCeldas != NULL) {
			cout << "Tablero actual: " << filasTablero << "x" << columnasTablero << endl;
		}
		else {
			cout << "Tablero actual: NO CREADO" << endl;
		}
		cout << "-------------------------------------------------------" << endl;
		cout << "Seleccione una opcion: ";
		cin >> opcionMenu;

		if (cin.fail()) {
			cin.clear();
			cin.ignore(1000, '\n');
			opcionMenu = -1;
		}

		switch (opcionMenu) {
		case 1: {
			if (tableroCeldas != NULL) liberarTablero(tableroCeldas, filasTablero, columnasTablero);

			configurarTablero(filasTablero, columnasTablero);
			crearTablero(tableroCeldas, filasTablero, columnasTablero);

			// --- NUEVO: Reservar memoria para palabras según tamaño del tablero ---
			if (listaPalabras != NULL) delete[] listaPalabras;
			capacidadPalabras = (filasTablero * columnasTablero) / 5;

			// Si el tablero es muy pequeño, aseguramos un mínimo de capacidad
			if (capacidadPalabras < 1) capacidadPalabras = 1;

			listaPalabras = new Palabra[capacidadPalabras];

			tableroGenerado = false;

			cout << "\nTablero de " << filasTablero << "x" << columnasTablero << " creado." << endl;
			system("pause");
			break;
		}
		case 2: { // 2. Mostrar tablero
			if (tableroCeldas == NULL) {
				cout << "\nError: Primero debes crear el tablero (Opcion 1)." << endl;
			}
			else {
				// Llama a tu función exacta con los 5 parámetros[cite: 1]
				mostrarTablero(tableroCeldas, filasTablero, columnasTablero, listaPalabras, capacidadPalabras); //[cite: 1]
			}
			system("pause");
			break;
		}
		case 3: {
			if (tableroCeldas == NULL) {
				cout << "\nError: Primero crea el tablero." << endl;
			}
			else {
				capacidadPalabras = registrarPalabras(listaPalabras, capacidadPalabras, filasTablero, columnasTablero);
				guardarPalabrasArchivo(listaPalabras, capacidadPalabras);
				cout << "\nPalabras registradas en memoria." << endl;
			}
			system("pause");
			break;
		}
		case 4: {
			if (tableroCeldas == NULL) {
				cout << "\nError: Primero crea el tablero." << endl;
			}
			else {
				capacidadPalabras = cargarRandom4Palabras(listaPalabras, capacidadPalabras);
				cout << "\n" << capacidadPalabras << " palabras cargadas del archivo en memoria." << endl;
			}
			system("pause");
			break;
		}
		case 5: { // 5. Registrar jugador
			limpiarPantalla(); //[cite: 1]
			cin.ignore();
			cout << "Ingrese nombre del jugador: ";
			getline(cin, jugadorActual.nombre);
			cout << "Ingrese la edad: ";
			cin >> jugadorActual.edad;
			jugadorActual.puntaje = 0;
			jugadorActual.palabrasEncontradas = 0;
			jugadorActual.partidas = 0;
			cout << "\nJugador '" << jugadorActual.nombre << "' registrado exitosamente." << endl;
			system("pause");
			break;
		}
		case 6: {
			if (tableroCeldas == NULL || capacidadPalabras == 0) {
				cout << "\nError: Primero crea el tablero y registra o carga palabras." << endl;
			}
			else {
				// Reiniciamos el tablero antes de insertar las palabras de la memoria
				for (int i = 0; i < filasTablero; i++)
					for (int j = 0; j < columnasTablero; j++) tableroCeldas[i][j] = '-';

				// Insertamos EXACTAMENTE la cantidad que hay en memoria
				for (int i = 0; i < capacidadPalabras; i++) {
					insertarPalabra(tableroCeldas, filasTablero, columnasTablero, listaPalabras[i]);
				}
				llenarLetrasAleatorias(tableroCeldas, filasTablero, columnasTablero);
				tableroGenerado = true;

				// Lanzamos la partida
				jugarPartida(tableroCeldas, filasTablero, columnasTablero, listaPalabras, capacidadPalabras, jugadorActual);
			}
			system("pause");
			break;
		}
		case 7: { // 7. Mostrar palabras encontradas
			limpiarPantalla(); //[cite: 1]
			cout << "======================================" << endl;
			cout << "        PALABRAS ENCONTRADAS          " << endl;
			cout << "======================================" << endl;
			bool hay = false;
			for (int i = 0; i < capacidadPalabras; i++) {
				if (listaPalabras[i].encontrada) {
					cout << "- " << listaPalabras[i].texto << endl;
					hay = true;
				}
			}
			if (!hay) cout << "Aun no has encontrado ninguna palabra en este tablero." << endl;
			system("pause");
			break;
		}
		case 8: { // 8. Mostrar ranking
			limpiarPantalla(); //[cite: 1]
			mostrarHistorial(); //[cite: 1]
			system("pause");
			break;
		}
		case 9: { // 9. Guardar partida
			if (jugadorActual.nombre == "Desconocido") {
				cout << "\nNo hay un jugador registrado para guardar." << endl;
			}
			else {
				// LLAMADA CORRECTA: Solo el nombre de la función y los valores
				guardarHistorial(jugadorActual.nombre, jugadorActual.puntaje, jugadorActual.palabrasEncontradas, filasTablero, columnasTablero);

				cout << "Partida guardada manualmente en el historial." << endl;
			}
			system("pause");
			break;
		}
		case 10: { // 10. Cargar partida
			limpiarPantalla(); //[cite: 1]
			cout << "--- CARGAR PARTIDA ---" << endl;
			cout << "(El sistema de archivos carga automaticamente mediante las opciones 4 y 8)" << endl;
			cout << "Proximamente: Modulo de restauracion completa de estado." << endl;
			system("pause");
			break;
		}
		case 0: { // 0. Salir
			cout << "\nSaliendo del juego..." << endl;
			// Liberar el tablero antes de cerrar para asegurar una salida limpia[cite: 1]
			liberarTablero(tableroCeldas, filasTablero, columnasTablero); //[cite: 1]
			break;
		}
		default:
			cout << "\nOpcion no valida. Intente de nuevo." << endl;
			system("pause");
		}

	} while (opcionMenu != 0);

	if (listaPalabras != NULL) delete[] listaPalabras;
	return 0;

}