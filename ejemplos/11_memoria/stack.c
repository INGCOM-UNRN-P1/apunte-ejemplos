/** @description: Demostración de variables locales sin inicializar en el stack (basura residual) y retorno de puntero colgante a variable local. */

#include <stdio.h>

// ERROR: retorna la dirección de un arreglo local en el stack que deja de ser válido al volver (dangling pointer)
int *funcionA()
{
    int a[10];
    return &a;
}

// Muestra el valor residual del stack en una variable local no inicializada
void funcionB()
{
    long int b;
    printf("En funcionB, variable 'b' sin inicializar: %ld\n", b);
    b = 20;
}

void funcionC()
{
    short int c;
    printf("En funcionC, variable 'c' sin inicializar: %hd\n", c);
    c = 30;
}

void funcionD()
{
    int d;
    printf("En funcionD, variable 'd' sin inicializar: %d\n", d);
}
int main()
{
    funcionA();
    funcionB();
    //    funcionC();
    // b apunta a memoria del stack ya liberada tras salir de funcionA()
    int *b = funcionA();
    b[0] = 10;
    printf("%d\n", b);
    funcionD();
}
