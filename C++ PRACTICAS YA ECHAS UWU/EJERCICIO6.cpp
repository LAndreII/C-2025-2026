//Pregunta 3
//En un vector A de 10 elementos, realizar un ingreso y listado de la informacion, luego se debe preguntar si se desa eliminar  pare o impare, en caso de que el 
//numero se repita solo se debe eliminar uno de ellos a los demas se debe poner 99
//Ejemplo:
//vector_a: 10 - 11 - 13 - 8 - 10 - 19 - 20 - 8 - 19 - 14
//numeros a eliminar : 1 - pares
//pasando al otro vector quedaria asi :
//vector_a: 11 - 13 - 99 - 19 - 19
#include <iostream>
#include<conio.h>
#include "Util.h"
#ifdef MAIN6

using namespace std;
int invertinum(int num) {
	int invertido = 0;
	invertido = (invertido * 10) + (num % 10);
	if (invertido = num)
		return 0;
	else
		return num;
}

int main() {
	int A[6] = { 1221, 3456, 1001, 7890, 2002, 4567 }, B[6], v, j = 0;
	for (int i = 0; i < 6; i++) {
		v = invertinum(A[i]);
		int k;
		for (k = 0; k < j; k++) {
			if (v == 0)
				break;
			else
				B[j++] = v;
		}
	}

	for (int i = 0; i < j; i++)
		cout << B[i];
}
#endif // MAIN6