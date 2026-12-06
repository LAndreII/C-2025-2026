#include <iostream>
#include <cctype>

using namespace std;
#ifdef MAIN19


#define N 100
struct Contacto {

	char telefono[20];
	char correo[40];

};


struct Paciente {

	int id;
	char nombre[40];
	Contacto info;
	float deuda;

};
void Registrar(Paciente lista[], int& total);
void consultar(Paciente lista[], int& total);
void mostrar(Paciente lista[], int& total);
void EliminarFisico(Paciente lista[], int& total);
void OrdenarPorNombre(Paciente lista[], int total);
int main() {
	Paciente* var_str_Paciente = new Paciente[N];
	int o = 0;
	int Total = 0;


	do
	{
		cout << "-----TABLA DE FUNCIONALIDADES DE LOS PACIENTES DE UNA CLINICA" << endl;
		cout << "1.REGISTRAR PACIENTE" << endl;
		cout << "2.CONSULTAR POR NOMBRE" << endl;
		cout << "3.MOSTRAR PACIENTES CON DEUDAS MAYOR A X" << endl;
		cout << "4.ELIMINAR FISICAMENTE UN PACIENTE " << endl;
		cout << "5.LISTAR TODOS LOS PACIENTES ORDENANDOS ASCENDENTEMENTE POR NOMBRE" << endl;
		cout << "6. SALIR " << endl;
		cin >> o;
		switch (o)
		{
		case 1:
			Registrar(var_str_Paciente, Total);
			break;
		case 2:
			consultar(var_str_Paciente, Total);
			break;
		case 3:
			mostrar(var_str_Paciente, Total);
			break;
		case 4:
			EliminarFisico(var_str_Paciente, Total);
			break;
		case 5:
			OrdenarPorNombre(var_str_Paciente, Total);
			break;
		case 6:
			break;
		}
	} while (o != 6);
}

void Registrar(Paciente lista[], int& total)
{
	int op = 0;

	if (total > 100) {
		cout << "EL INGRESO DE PACIENTES ESTA LLENO" << endl;
		return;
	}

	cout << "---REGISTRAR PACIENTE----" << endl;
	do
	{
		cout << "1 : SI" << endl << "2: NO " << endl;
		cin >> op;

		switch (op)
		{
		case 1:
			char o;
			cout << " INGRESE EL ID " << total + 1 << endl; cin >> lista[total].id;
			cout << " INGRESE EL NOMBRE" << endl;
			cin.getline(lista[total].nombre, 40);
			for (int i = 0; lista[total].nombre[i] != '\0'; i++) {
				lista[total].nombre[i] = toupper(lista[total].nombre[i]);
			}


			cout << " INGRESE EL CONTACTO DE CORREO " << endl; cin >> lista[total].info.correo;
			cout << " INGRESE EL CONTACTO NUMERO " << endl; cin >> lista[total].info.telefono;
			cout << " INGRESE LA DEUDA" << endl; cin >> lista[total].deuda;
			total += 1;
			cout << "INGRESAR MAS ?" << "NO = N" << endl;
			cin >> o;
			if (o == 'N') {
				return;
			}
			break;
		case 2:
			cout << "SALDRAS DEL SISTEMA" << endl;
			break;
		}
	} while (op != 2);



}

void consultar(Paciente lista[], int& total) {






	int op = 0, id = 0;
	char c;
	string n;
	do
	{
		cout << "---CONSULTAR PACIENTE----" << endl;
		cout << "1 : SI" << endl << "2: NO " << endl;
		cin >> op;
		switch (op)
		{
		case 1:
			char o;
			cout << "POR CUAL NOMBRE O ID?" << " USE LAS INICIALES " << endl;
			cin >> c;
			if (c == 'N') {
				cout << " INGRESE EL NOMBRE" << endl; cin >> n;
				for (int i = 0; i < total; i++)
				{
					if (lista[i].nombre == n) {
						cout << " PACIENTE ENCONTRADO:" << endl;
						cout << " EL ID ES TAL " << lista[i].id << endl;
						cout << "  EL CONTACTO DEL CORREO ES TAL " << lista[i].info.correo << endl;
						cout << " EL CONTACTO DE TELEFONO ES TAL " << lista[i].info.telefono << endl;
						cout << " LA DEUDA ES TAL DEL PACIENTE " << lista[i].deuda << endl;
						return;
					}
					cout << "NO SE LGORO ENCONTRO A NADIE CON ESE NOMBRE";
					return;
				}


			}
			if (c == 'I') {
				cout << " INGRESE EL ID" << endl; cin >> id;
				for (int i = 0; i < total; i++)
				{
					if (lista[i].id == id) {
						cout << " PACIENTE ENCONTRADO:" << endl;
						cout << " EL NOMBRE ES TAL " << lista[i].nombre << endl;
						cout << "  EL CONTACTO DEL CORREO ES TAL " << lista[i].info.correo << endl;
						cout << " EL CONTACTO DE TELEFONO ES TAL " << lista[i].info.telefono << endl;
						cout << " LA DEUDA ES TAL DEL PACIENTE " << lista[i].deuda << endl;
						return;
					}
					cout << "NO SE LGORO ENCONTRO A NADIE CON ESE ID";
					return;
				}
			}
			cout << " DESEAS BUSCAR A MAS GENTE?" << endl; cin >> o;
			if (o == 'N') {
				return;
			}
			break;
		case 2:
			cout << "SALDRAS DEL SISTEMA" << endl;
			break;
		}
	} while (op != 2);
}

void mostrar(Paciente lista[], int& total) {

	int op = 0, d = 0;
	char c;
	string n;
	do
	{
		cout << "---MOSTRAR PACIENTE MAYOR A X DEUDA----" << endl;
		cout << "1 : SI" << endl << "2: NO " << endl;
		cin >> op;
		switch (op)
		{
		case 1:
			char o;
			cout << "ESCRIBA LA X DEUDA" << endl;
			cin >> d;
			for (int i = 0; i < total; i++)
			{
				if (lista[i].deuda == d) {
					cout << " PACIENTE ENCONTRADO:" << endl;
					cout << " EL NOMBRE DEL PACIENTE ES TAL  " << lista[i].nombre << endl;
					cout << " EL ID ES TAL " << lista[i].id << endl;
					cout << "  EL CONTACTO DEL CORREO ES TAL " << lista[i].info.correo << endl;
					cout << " EL CONTACTO DE TELEFONO ES TAL " << lista[i].info.telefono << endl;
					cout << " LA DEUDA ES TAL DEL PACIENTE " << lista[i].deuda << endl;
				}
			}
			cout << " DESEAS HACER OTRO RANKING?" << endl; cin >> o;
			if (o == 'N') {
				return;
			}
			break;
		case 2:
			cout << "SALDRAS DEL SISTEMA" << endl;
			break;
		}
	} while (op != 2);
}

void EliminarFisico(Paciente lista[], int& total) {
	int posicionEncontrada = -1;
	int id = 0;
	cout << " INGRESE EL ID A ELIMINAR" << endl; cin >> id;
	for (int i = 0; i < total; i++) {
		if (lista[i].id == id) {
			posicionEncontrada = i;
			break;
		}
	}

	if (posicionEncontrada != -1) {

		for (int i = posicionEncontrada; i < total - 1; i++) {
			lista[i] = lista[i + 1];
		}
		total--;
		cout << "Paciente eliminado fisicamente y arreglo reordenado." << endl;
	}
	else {
		cout << "Paciente no encontrado." << endl;
	}
}

void OrdenarPorNombre(Paciente lista[], int total) {
	if (total <= 1) {
		return;
	}

	for (int i = 0; i < total - 1; i++) {
		for (int j = 0; j < total - i - 1; j++) {
			if (strcmp(lista[j].nombre, lista[j + 1].nombre) > 0) {

				Paciente temporal = lista[j];
				lista[j] = lista[j + 1];
				lista[j + 1] = temporal;

			}
		}
	}
}
#endif // MAIN19