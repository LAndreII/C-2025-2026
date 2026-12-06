#include <iostream>
#include <fstream>
#include "Util.h"
#include <string>
#include <Windows.h>

using namespace std;
#ifdef MAIN1
struct Alumno
{
	string codigo_a;
	string nombre_a;
	int ciclo;
	bool Estado;
};

struct Curso
{
	int codigo_c;
	string nombre_c;
	int creditos;
	int vacantes_t;
	int vacantes_d;
};

struct DatosCursoMatriculado
{
	string codigo_dc;
	int creditos;
};

struct Matricula
{
	string codAlummno;
	int cantCursos;
	DatosCursoMatriculado datos[10];
};


void Alumnos(int& ca, int& a, Alumno alumnos[]);
void registrarAlumnos(int& ca, int& a, Alumno alumnos[]);
void listarAlumnos(int ca, Alumno alumnos[]);
void consultarAlumnos(int ca, Alumno alumnos[]);
void cambiarEstado(int ca, Alumno alumnos[]);

void Cursos(int& cc, int& c, Curso cursos[]);
void Registrar_cursos(int& cc, int& c, Curso cursos[]);
void Listarlos_cursos(int cc, int c, Curso cursos[]);
void consultarCursos(int cc, int c, Curso cursos[]);
void Actualizar_vacantes(int& cc, int& c, Curso cursos[]);

int main() {
	int op, a = 0, c = 0, ca = 0, cc = 0;

	do {
		cout << " INGRESE LA CANTIDAD DE ALUMNOS QUE DESEAS INGRESAR " << endl;
		cin >> a;
	} while (a == 0);

	do {
		cout << " INGRESE LA CANTIDAD DE CURSO QUE DESEAS INGRESAR " << endl;
		cin >> c;
	} while (c == 0);

	Alumno* alumnos = new Alumno[a];
	Curso* cursos = new Curso[c];


	do
	{
		system("cls");
		cout << " BIENVENIDO AL SISTEMA DE ADMINISTRACION DE UNIUPC " << endl;
		cout << " 1.REGISTRAR ALUMMNOS " << endl;
		cout << " 2.REGISTRAR CURSOS " << endl;
		cout << " 3.REGISTRAR MATRICULA " << endl;
		cout << " 4.REPORTES " << endl;
		cout << " 5.SALIR " << endl;
		cin >> op;
		switch (op)
		{
		case 1:
			Alumnos(ca, a, alumnos);
			break;
		case 2:
			Cursos(cc, c, cursos);
			break;
		case 3:
			Matricula();
			break;
		case 4:
			//reportes();
			break;
		default:
			cout << " ESCRIBISTE ALGO INCORRECTO XD";
			break;
		}
		system("pause");
	} while (op != 5);



	//delete 
}
void registrarAlumnos(int& ca, int& a, Alumno alumnos[]) {
	int e;

	if (ca == a) {
		cout << "No hay espacio disponible." << endl;
		return;
	}

	int op;
	do
	{
		cout << " INGRESE EL CODIGO DEL ALUMNO " << ca + 1 << endl; cin >> alumnos[ca].codigo_a;
		cout << " INGRESE EL NOMBRE DEL ALUMNO " << endl; cin >> alumnos[ca].nombre_a;
		cout << " INGRESE EL CICLO DEL ALUMNO " << endl; cin >> alumnos[ca].ciclo;
		cout << " INGRESE EL ESTADO DEL ALUMNO " << endl; cin >> e;
		while (e != 1 && e != 0) {
			cout << "Valor incorrecto. Ingrese 1 (Activo) o 0 (Retirado): ";
			cin >> e;
		}
		alumnos[ca].Estado = (e == 1);
		ca++;
		cout << " SI DESEA INGRESAR MAS ALUMNOS?  1: si, 2: no" << endl; cin >> op;
		if (op == 2) { break; }
	} while (ca != a);
}
void listarAlumnos(int ca, Alumno alumnos[]) {

	for (int i = 0; i < ca; i++)
	{
		cout << " EL CODIGO DEL ALUMNO " << ca + 1 << endl << alumnos[i].codigo_a;
		cout << " EL NOMBRE DEL ALUMNO " << endl << alumnos[i].nombre_a;
		cout << " EL CICLO DEL ALUMNO " << endl << alumnos[i].ciclo;
		cout << " EL ESTADO DEL ALUMNO " << endl;
		if (alumnos[i].Estado == true) {
			cout << " ACTIVO ";
		}
		else
		{
			cout << " RETIRADO ";
		}
	}
}
void consultarAlumnos(int ca, Alumno  alumnos[]) {
	string bus;
	do
	{
		cout << " INGRESE EL ALUMNO A CONSULTAR " << endl;
		cin >> bus;
	} while (true);

	for (int i = 0; i < ca; i++)
	{
		if (alumnos[ca].codigo_a == bus)
		{
			cout << " EL CODIGO DEL ALUMNO " << ca + 1 << endl << alumnos[i].codigo_a;
			cout << " EL NOMBRE DEL ALUMNO " << endl << alumnos[i].nombre_a;
			cout << " EL CICLO DEL ALUMNO " << endl << alumnos[i].ciclo;
			cout << " EL ESTADO DEL ALUMNO " << endl;
			if (alumnos[i].Estado == true) {
				cout << " ACTIVO ";
			}
			else
			{
				cout << " RETIRADO ";
			}
		}
	}
	return;
}
void cambiarEstado(int ca, Alumno alumnos[]) {
	string bus;
	int e;
	do
	{
		cout << " INGRESE EL ALUMNO A CAMBIAR ESTADO " << endl;
		cin >> bus;
	} while (true);

	for (int i = 0; i < ca; i++)
	{
		if (alumnos[ca].codigo_a == bus)
		{
			cout << " EL CODIGO DEL ALUMNO " << ca + 1 << endl << alumnos[i].codigo_a;
			cout << " EL NOMBRE DEL ALUMNO " << endl << alumnos[i].nombre_a;
			cout << " EL CICLO DEL ALUMNO " << endl << alumnos[i].ciclo;
			cout << " EL ESTADO DEL ALUMNO " << endl;
			if (alumnos[i].Estado == true) {
				cout << " ACTIVO ";
			}
			else
			{
				cout << " RETIRADO ";
			}
			cout << " INGRESE EL ESTADO DEL ALUMNO A CAMBIAR " << endl; cin >> e;
			while (e != 1 && e != 0) {
				cout << "Valor incorrecto. Ingrese 1 (Activo) o 0 (Retirado): ";
				cin >> e;
			}
			alumnos[ca].Estado = (e == 1);
		}
	}
	return;
}
void Alumnos(int& ca, int& a, Alumno alumnos[]) {
	int op;
	do
	{

		cout << " ESTE ES EL REGISTRO DE ALUMNOS " << endl;
		cout << " QUE ES LO QUE DESEAS HACER? " << endl;
		cout << " 1.REGISTRAR ALUMMNOS " << endl;
		cout << " 2.LISTAR ALUMMNOS " << endl;
		cout << " 3.CONSULTAR POR CODIGO " << endl;
		cout << " 4.CAMBIAR SU ESTADO " << endl;
		cout << " 5.SALIR " << endl;
		cin >> op;
		switch (op)
		{
		case 1:
			registrarAlumnos(ca, a, alumnos);
			break;
		case 2:
			listarAlumnos(ca, alumnos);
			break;
		case 3:
			consultarAlumnos(ca, alumnos);
			break;
		case 4:
			cambiarEstado(ca, alumnos);
			break;
		default:
			break;
		}
	} while (op != 5);
}

void Cursos(int& cc, int& c, Curso cursos[]) {
	int op;
	do
	{

		cout << " ESTE ES EL REGISTRO DE ALUMNOS " << endl;
		cout << " QUE ES LO QUE DESEAS HACER? " << endl;
		cout << " 1.REGISTRAR CURSOS " << endl;
		cout << " 2.LISTAR CURSOS" << endl;
		cout << " 3.CONSULTAR CURSOS " << endl;
		cout << " 4.CAMBIAR VACANTES CURSOS " << endl;
		cout << " 5.SALIR " << endl;
		cin >> op;
		switch (op)
		{
		case 1:
			Registrar_cursos(cc, c, cursos);
			break;
		case 2:
			Listarlos_cursos(cc, c, cursos);
			break;
		case 3:
			consultarCursos(cc, c, cursos);
			break;
		case 4:
			Actualizar_vacantes(cc, c, cursos);
			break;
		default:
			break;
		}
	} while (op != 5);
}
void Registrar_cursos(int& cc, int& c, Curso Cursos[]) {


	if (cc == c) {
		cout << "No hay espacio disponible para mas Cursos." << endl;
		return;
	}

	int op;
	do
	{
		cout << " INGRESE EL CODIGO DEL CURSO " << cc + 1 << endl; cin >> Cursos[cc].codigo_c;
		cout << " INGRESE EL NOMBRE DEL CURSO " << endl; cin >> Cursos[cc].nombre_c;
		cout << " INGRESE LOS CREDITOS DEL CURSO " << endl; cin >> Cursos[cc].creditos;
		cout << " INGRESE LAS VACANTES DISPONIBLES " << endl; cin >> Cursos[cc].vacantes_d;
		cout << " INGRESE LAS VACANTES TOTALES " << endl; cin >> Cursos[cc].vacantes_t;
	} while (cc != c);
}
void Listarlos_cursos(int cc, int c, Curso Cursos[]) {
	for (int i = 0; i < cc; i++)
	{
		cout << " EL CODIGO DEL CURSO " << cc + 1 << endl << Cursos[i].codigo_c;
		cout << " EL NOMBRE DEL CURSO " << endl << Cursos[i].nombre_c;
		cout << " LOS CREDITOS DEL CURSO " << endl << Cursos[i].creditos;
		cout << " LOS CREDITOS DEL CURSO " << endl; cin >> Cursos[cc].creditos;
		cout << " LAS VACANTES DISPONIBLES " << endl; cin >> Cursos[cc].vacantes_d;
		cout << " LAS VACANTES TOTALES " << endl; cin >> Cursos[cc].vacantes_t;
	}
}
void consultarCursos(int cc, int c, Curso Cursos[]) {
	int bus;
	do
	{
		cout << " INGRESE EL CURSO A CONSULTAR " << endl;
		cin >> bus;
	} while (true);

	for (int i = 0; i < cc; i++)
	{
		if (Cursos[cc].codigo_c == bus)
		{
			cout << " EL CODIGO DEL CURSO " << cc + 1 << endl << Cursos[i].codigo_c;
			cout << " EL NOMBRE DEL CURSO " << endl << Cursos[i].nombre_c;
			cout << " LOS CREDITOS DEL CURSO " << endl << Cursos[i].creditos;
			cout << " LOS CREDITOS DEL CURSO " << endl; cin >> Cursos[cc].creditos;
			cout << " LAS VACANTES DISPONIBLES " << endl; cin >> Cursos[cc].vacantes_d;
			cout << " LAS VACANTES TOTALES " << endl; cin >> Cursos[cc].vacantes_t;
		}
	}
	return;
}
void Actualizar_vacantes(int& cc, int& c, Curso Cursos[]) {
	int bus;
	int e;
	do
	{
		cout << " INGRESE EL CURSO ACTUALIZAR SUS VACANTES " << endl;
		cin >> bus;
	} while (true);

	for (int i = 0; i < cc; i++)
	{
		if (Cursos[cc].codigo_c == bus)
		{
			cout << " EL CODIGO DEL CURSO " << cc + 1 << endl << Cursos[i].codigo_c;
			cout << " EL NOMBRE DEL CURSO " << endl << Cursos[i].nombre_c;
			cout << " LOS CREDITOS DEL CURSO " << endl << Cursos[i].creditos;
			cout << " LOS CREDITOS DEL CURSO " << endl; cin >> Cursos[cc].creditos;
			cout << " LAS VACANTES DISPONIBLES " << endl; cin >> Cursos[cc].vacantes_d;
			cout << " LAS VACANTES TOTALES " << endl; cin >> Cursos[cc].vacantes_t;
			cout << " INGRESE LA CANTIDAD DE VACANTES A CAMBIAR " << endl; cin >> e;
			while (e != 0) {
				cout << "Valor incorrecto ";
				cin >> e;
			}
			Cursos[i].vacantes_d = e;
		}
	}
	return;



}

#endif

