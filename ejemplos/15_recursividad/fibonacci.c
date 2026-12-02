/** @description: Cálculo recursivo del n-ésimo término de la sucesión de Fibonacci recibido por línea de comandos (complejidad exponencial O(2^n)). */
#include <stdio.h>
#include <stdlib.h>

// Calcula el término de Fibonacci de forma recursiva directa
long fibonacci(int termino)
{
    // Casos base: F(0) = 0 y F(1) = 1
    if (termino == 0)
    {
        return 0L;
    }
    else if (termino == 1)
    {
        return 1L;
    }
    // Caso recursivo: F(n) = F(n - 1) + F(n - 2)
    else
    {
        return fibonacci(termino - 1) + fibonacci(termino - 2);
    }
}

int main(int argc, char *argv[])
{
    // Verifica que se haya pasado exactamente un argumento por línea de comandos
    if (argc == 2)
    {
        int termino = atoi(argv[1]);
        long resultado = fibonacci(termino);
        printf("Fibonacci termino %d es %ld\n", termino, resultado);
    }
    else
    {
        printf("Calculo de fibonacci\n");
        printf("\tUso: %s n\n", argv[0]);
    }
    return 0;
}
