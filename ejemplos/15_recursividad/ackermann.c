/** @description: Implementación de la función recursiva de Ackermann, ejemplo clásico de función computable de crecimiento extremadamente rápido (no primitiva recursiva). */
#include <stdio.h>

// Calcula la función de Ackermann A(m, n) mostrando cada par de parámetros evaluado
unsigned long long ackermann(int m, int n)
{
    printf("%d/%d\n", n, m);
    // Caso base: A(0, n) = n + 1
    if (m == 0)
    {
        return n + 1;
    }
    // Caso recursivo 1: A(m, 0) = A(m - 1, 1) para m > 0
    else if ((m > 0) && (n == 0))
    {
        return ackermann(m - 1, 1);
    }
    // Caso recursivo 2: doble recursión anidada A(m - 1, A(m, n - 1))
    else
    {
        return ackermann(m - 1, ackermann(m, n - 1));
    }
}

int main()
{
    int n = 4;
    int m = 2;
    // Se evalúa la función con valores pequeños debido al rápido crecimiento de llamadas
    unsigned long long int resultado = ackermann(n, m);
    printf("n=%d, m=%d ackermann=%llu\n", n, m, resultado);
    return 0;
}
