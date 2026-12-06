#include <iostream>
#include "Util.h"
using namespace std;
#ifdef MAIN4
#define N 2 
struct notas { //estructura secundaria
	int nota1;
	int nota2;
	int nota3;
};
struct alumno { //estructura principal
	string nombrecurso;
	string nombrealu;
	int prom; //se calcula de las notas del alumno
	notas v_str_notas;//campo anidado proveniente de otra estructura notas
}v_str_alumno[N];//declarando mi variable struct

int main() {
	//struct alumno v_str_alumno[N]; <- en caso se quiera definir ebn esta ubicacion

	cout << "\nIngreso de Datos a la Estructura Alumno" << endl;
	for (int i = 0; i < N; i++) {
		cout << "--- Registro Nro: " << i + 1 << " ---" << endl;
		cout << "Ingrese Nombre Curso[" << i << "]: "; cin >> v_str_alumno[i].nombrecurso;
		cout << "Ingrese Nombre Alumno[" << i << "]: "; cin >> v_str_alumno[i].nombrealu;
		//campos de la estructura anidada
		cout << "Ingrese Nota1: "; cin >> v_str_alumno[i].v_str_notas.nota1;
		cout << "Ingrese Nota2: "; cin >> v_str_alumno[i].v_str_notas.nota2;
		cout << "Ingrese Nota3: "; cin >> v_str_alumno[i].v_str_notas.nota3;
		//se calcula el promedio y se inserta en el campo prom
		v_str_alumno[i].prom = (v_str_alumno[i].v_str_notas.nota1 + v_str_alumno[i].v_str_notas.nota2 + v_str_alumno[i].v_str_notas.nota3) / 3;
	}
	cout << "\nListado de Datos a la Estructura Alumno" << endl;
	for (int i = 0; i < N; i++) {
		cout << "--- Registro Nro: " << i + 1 << " ---" << endl;
		cout << "Curso : " << v_str_alumno[i].nombrecurso << " - " << "Alumno: " << v_str_alumno[i].nombrealu;
		cout << " - Nota : " << v_str_alumno[i].v_str_notas.nota1 << " - " << v_str_alumno[i].v_str_notas.nota2;
		cout << " - " << v_str_alumno[i].v_str_notas.nota3 << " ==> Promedio: " << v_str_alumno[i].prom << endl;
	}
}

#endif