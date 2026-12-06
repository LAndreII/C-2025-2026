#include <iostream>
#include "Util.h"
using namespace std;
#ifdef MAIN2
#define N 2 ////definicion de una constante para el tamaño del Arrays
struct str_datosAlumno {//definicion de la estructura de datos
	int codigo;
	string nombre;
	int edad;
	string curso;
	float nota;
	char activo;//indicador
};	//tambien se podria realizar la definicion de la var de esta manera -> }var_str_alumno[N];
int main()
{
	str_datosAlumno* var_str_alumno = new str_datosAlumno[N];//Trabajando Struct y Arrays Dinamicos
	cout << "\nIngreso de Datos a la Estructura Alumno" << endl;
	for (int i = 0; i < N; i++)//recorreo el arrays
	{
		cout << "--- Registro Nro: " << i + 1 << " ---" << endl;
		cout << "Ingrese Codigo[" << i << "]: "; cin >> var_str_alumno[i].codigo;
		cout << "Ingrese Nombre[" << i << "]: "; cin >> var_str_alumno[i].nombre;
		cout << "Ingrese Edad[" << i << "]: "; cin >> var_str_alumno[i].edad;
		cout << "Ingrese Curso[" << i << "]: "; cin >> var_str_alumno[i].curso;
		cout << "Ingrese Nota[" << i << "]: "; cin >> var_str_alumno[i].nota;
		var_str_alumno[i].activo = 'S';
	}
	cout << "\nListado de Registros de la Estructura Alumno" << endl;
	for (int i = 0; i < N; i++)//recorreo el arrays
	{
		if (var_str_alumno[i].activo == 'S') {
			cout << "--- Registro Nro: " << i + 1 << " ---" << endl;
			cout << "Codigo: " << var_str_alumno[i].codigo << " - Nombre: " << var_str_alumno[i].nombre;
			cout << " Edad: " << var_str_alumno[i].edad << " - Curso: " << var_str_alumno[i].curso;
			cout << " - Nota: " << var_str_alumno[i].nota << endl;
		}
	}


	cout << "\nConsultando por Codigo de Alumno" << endl;
	int codigo_cons, encontrado = 0;
	cout << "Ingrese codigo de consultar: "; cin >> codigo_cons;
	for (int i = 0; i < N; i++) {
		if (var_str_alumno[i].codigo == codigo_cons) {
			cout << "Codigo encontrado - Pos: " << i << " - Datos: " << endl;
			cout << "Codigo: " << var_str_alumno[i].codigo << " - Nombre: " << var_str_alumno[i].nombre;
			cout << " Curso: " << var_str_alumno[i].curso << " - Nota: " << var_str_alumno[i].nota << endl;
			encontrado = 1;//significa que encontro el codigo a buscar
			break;
		}
	}
	if (encontrado == 0)
		cout << "El Codigo Buscado NO se encuentra en los registros de Alumnos" << endl;

	cout << "\Elimnando Registro por Codigo de Alumno" << endl;
	encontrado = 0;
	cout << "Ingrese codigo a Eliminar: "; cin >> codigo_cons;
	for (int i = 0; i < N; i++) {
		if (var_str_alumno[i].codigo == codigo_cons && var_str_alumno[i].activo == 'S') {
			var_str_alumno[i].activo = 'N';
			encontrado = 1;
			cout << "Codigo " << codigo_cons << " - Eliminado...!!!!" << endl;
		}
	}
	if (encontrado == 0)
		cout << "El codigo NO EXISTE, No se puede Eliminar" << endl;
}
#endif
