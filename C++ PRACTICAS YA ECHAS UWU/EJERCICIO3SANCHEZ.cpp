#include <iostream>
#include "Util.h"
using namespace std;
#ifdef MAIN3
#define N 2 ////definicion de una constante para el tamaño del Arrays
struct str_datosAlumno {//definicion de la estructura de datos
	int codigo;
	string nombre;
	int edad;
	string curso;
	float nota;
	char activo;//indicador
};	//tambien se podria realizar la definicion de la var de esta manera -> }var_str_alumno[N];
void f_ingreso_str(str_datosAlumno* var_str_alumno) {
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
}
void f_listado_str(str_datosAlumno* var_str_alumno) {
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
}
void f_consulta_str(str_datosAlumno* var_str_alumno) {
	int encontrado = 0;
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

}
void f_eliminar_str(str_datosAlumno* var_str_alumno) {
	cout << "\Elimnando Registro por Codigo de Alumno" << endl;
	int encontrado = 0, codigo_cons;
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
int main()
{
	str_datosAlumno* var_str_alumno = new str_datosAlumno[N];//Trabajando Struct y Arrays Dinamicos
	int op;
	do {
		cout << "Mantenimiento de Registros" << endl;
		cout << "1 - Ingreso de Registro" << endl;
		cout << "2 - Listado de Registro" << endl;
		cout << "3 - Consulta de Registro" << endl;
		cout << "4 - Eliminacion de Registro" << endl;
		cout << "5 - Salir" << endl;
		cout << "Ingrese Opcion a Seleccionar: "; cin >> op;
		switch (op) {
		case 1: f_ingreso_str(var_str_alumno); break;
		case 2: f_listado_str(var_str_alumno); break;
		case 3: f_consulta_str(var_str_alumno); break;
		case 4: f_eliminar_str(var_str_alumno); break;

		}
	} while (op != 5);
	cout << "Saliendo del Sistema" << endl;



}
#endif
