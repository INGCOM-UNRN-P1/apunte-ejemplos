

/** @description: Cálculo recursivo del factorial de un número entero imprimiendo el descenso de las llamadas hasta el caso base. */
#include <stdio.h>

// Calcula valor! de forma recursiva (complejidad O(n) en tiempo y pila)
long factorial(long valor)
{
    // Caso base: 0! = 1 (detiene la recursión cuando valor < 1)
    if (valor < 1)
    {
        printf("fin!\n");
        return 1;
    }
    // Caso recursivo: valor! = valor * (valor - 1)!
    else
    {
        printf("valor %ld\n", valor);
        return valor * factorial(valor - 1L);
    }
}

int main()
{
    long valor = 10L;
    long resultado = factorial(valor);
    printf("%ld!=%ld\n", valor, resultado);
    return 0;
}
