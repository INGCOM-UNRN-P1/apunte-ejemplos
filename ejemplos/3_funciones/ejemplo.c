/** @description: Demostración de recursión trazando la ejecución antes (ida) y después (vuelta) de la llamada recursiva. */
#include <stdio.h>

long funcion(long valor)
{
    if (valor < 1)
    {
        // Caso base: detiene la recursión
        printf("fin! %ld\n", valor);
        return 1;
    }
    else
    {
        // Fase de ida (antes de la llamada recursiva)
        printf("previo: %ld\n", valor);
        long resultado = valor + funcion(valor - 1);
        // Fase de vuelta (al retornar la llamada recursiva)
        printf("posterior: %ld - %ld\n", valor, resultado);
        return resultado;
    }
}

int main()
{
    long valor = 10L;
    long resultado = funcion(valor);
    printf("%ld=%ld\n", valor, resultado);
    return 0;
}
