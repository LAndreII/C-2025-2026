#include <iostream>
#include <cstdlib>
#include<stdlib.h>
#include <ctime>
#include "Util.h"//libreria usuario
using namespace std;
//#define FIL 10
//#define COL 10
#ifdef MAIN16//empieza la etiqueta

//void generar_datos(int* edades, int N)
//{
//    srand(time(0));   //define una variable tipo Random q genera aleatorios
//    for (int i = 0; i < N; i++)
//        edades[i] = 5 + rand() % (18 - 5 + 1); //genera valores aleatorios entre 5 y 18
//}



int main() {
    char abc[] = { 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'Ñ', 'O', 'P', 'Q', 'R', 'S', 'R', 'U', 'V', 'W', 'X', 'Y', 'Z' };
    int nums[100];
    srand(time(NULL));
    for (int i = 0; i < 100; i++)
    {
        nums[i] = (rand() % 26) + 1;
    }
    cout << " holi ";
    for (int i = 0; i < 100; i++)
        cout << nums[i] << " ";


}
#endif