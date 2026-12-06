#include <iostream>
#include <cstdlib>
#include <ctime>
#include <conio.h>
#include "Util.h"
using namespace std;
#ifdef MAIN13
void generar_datos(int* edades, int N)
{
	srand(time(0));   //define una variable tipo Random q genera aleatorios
	for (int i = 0; i < N; i++)
		edades[i] = 5 + rand() % (18 - 5 + 1); //genera valores aleatorios entre 5 y 18
}
void imprimir_datos(int* edades, int N)
{
	for (int i = 0; i < N; i++)
		cout << "Edades[" << i << "]: " << edades[i] << endl;
	cout << endl;
}




void ordenar_datos(int* edades, int N)
{   //Ordenamiento con el metodo Burbuja
	int aux; //un temporal que ayuda al intercambio 
	for (int i = 0; i < N - 1; i++)
	{
		for (int j = i + 1; j < N; j++)
			if (edades[i] > edades[j])     //ascendente
			{
				aux = edades[i];
				edades[i] = edades[j];
				edades[j] = aux;
			}
	}
}

void consulta_dato(int* edades, int N, int edad) {
	int sw = 0;
	cout << "Elemento Encontrado: " << endl;
	for (int pos = 0; pos < N; pos++) {
		if (edades[pos] == edad) {
			cout << "Posicion : " << pos << endl;
			sw = 1;
		}
	}
	if (sw == 0)
		cout << "No se encontro Ningun Elemento que coincida!!!!" << endl;
	_getch();
}
int elimina_dato_logico(int* edades, int N, int edad) {
	int sw = 0;
	for (int pos = 0; pos < N && sw == 0; pos++) {
		if (edades[pos] == edad)
		{
			edades[pos] = -1;
			sw = pos + 1;
		}
	}
	return sw;
}

void main()
{
	int N, edad;
	do {
		cout << "Ingrese el cantidad de alumnos en salon : "; cin >> N;
	} while (N <= 0 || N > 30);

	int* edades = new int[N]; // declara arreglo dinámico de N
	generar_datos(edades, N);
	imprimir_datos(edades, N);

	ordenar_datos(edades, N);
	imprimir_datos(edades, N);
	cout << "Ingrese edad a Consultar: "; cin >> edad;
	consulta_dato(edades, N, edad);
	elimina_dato_logico(edades, N, edad);
	//eliminacion Fisica de Todo el Vector
	delete[] edades;
	_getch();
}
#endif