#include <iostream>
#include "Util.h"
using namespace std;
#ifdef MAIN5
//Se píde ingresar la cantidad de notas que puede tener ese curso
#define N 3 
struct notas { //estructura secundaria
	int nota;
};
struct alumno { //estructura principal
	string nombrecurso;
	string nombrealu;
	int cantNotas;
	int prom; //se calcula de las notas del alumno
	notas* v_str_notas;//campo anidado proveniente de otra estructura notas
};
alumno v_str_alumno[N];//declarando mi variable struct como global
void ingreso() {
	cout << "Ingreso de Datos a los Registros de Alumnos" << endl;
	for (int i = 0; i < N; i++)
	{
		cout << "\nAlumno " << i + 1 << endl;
		cout << "Nombre Alumno: "; cin >> v_str_alumno[i].nombrealu;
		cout << "Nombre Curso: "; cin >> v_str_alumno[i].nombrecurso;
		cout << "Cantidad de notas: "; cin >> v_str_alumno[i].cantNotas;
		// reservar memoria y creando la variable
		v_str_alumno[i].v_str_notas = new notas[v_str_alumno[i].cantNotas];
		int suma = 0;
		//Ingreso de las notas
		for (int j = 0; j < v_str_alumno[i].cantNotas; j++)
		{
			cout << "Nota " << j + 1 << ": "; cin >> v_str_alumno[i].v_str_notas[j].nota;
			suma += v_str_alumno[i].v_str_notas[j].nota;
		}
		v_str_alumno[i].prom = (float)suma / v_str_alumno[i].cantNotas;
	}
}
void listado()
{
	cout << "Listadio de Datos a los Registros de Alumnos" << endl;
	for (int i = 0; i < N; i++)
	{
		cout << "\nAlumno : " << v_str_alumno[i].nombrealu << endl;
		cout << "Curso   : " << v_str_alumno[i].nombrecurso << endl;
		cout << "Notas   : ";
		//recorrido de los registros(cant de notas)de la struct notas
		for (int j = 0; j < v_str_alumno[i].cantNotas; j++)
			cout << v_str_alumno[i].v_str_notas[j].nota << " ";
		cout << endl;
		cout << "Promedio: " << v_str_alumno[i].prom << endl;
	}
}
void liberarMemoria()
{
	for (int i = 0; i < N; i++)
	{
		delete[] v_str_alumno[i].v_str_notas;
	}
}
int main() {
	ingreso();
	listado();
	liberarMemoria();
}
#endif