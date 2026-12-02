/** @description: Demostración de escritura fuera de límites (buffer overflow): C no verifica los límites de un arreglo en tiempo de ejecución. */
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int arreglo[10];
    // PELIGRO: el arreglo tiene 10 elementos (índices 0..9), pero el lazo escribe hasta 99 (comportamiento indefinido)
    for (size_t i = 0; i < 100; i++)
    {
        if (i % 5 == 0)
        {
            printf("\n");
        }
        arreglo[i] = 0;
        //        printf("%zu/%d|",i, arreglo[i]);
        printf("%zu, ", i);
    }
    return 0;
}
