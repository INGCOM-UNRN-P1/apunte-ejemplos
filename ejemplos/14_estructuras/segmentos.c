/** @description: Muestra las direcciones de memoria de variables globales, estáticas, locales y dinámicas para ilustrar los segmentos de memoria (Data, BSS, Stack y Heap). */
#include <stdio.h>
#include <stdlib.h>

// Código aportado por https://github.com/engineer01724

int global = 20;      // Variable global inicializada (segmento Data)
int global_no_inic;   // Variable global sin inicializar (segmento BSS)

int main(void)
{
    int local = 30;               // Variable automática local (segmento Stack)
    static int estatica = 25;     // Variable estática local inicializada (segmento Data)
    int *dinamic = (int *)malloc(sizeof(int)); // Memoria dinámica (segmento Heap)
    if (dinamic != NULL)
    {
        *dinamic = 76;

        // Se imprimen las direcciones para observar la distribución de segmentos
        printf("estatica (segmento datos): %p\n", (void *)&estatica);
        printf("Local (segmento Stack): %p\n", (void *)&local);
        printf("global (segmento datos): %p\n", (void *)&global);
        printf("global_no_inicializada (segmento datos): %p\n",
               (void *)&global_no_inic);
        printf("dinamica (Segmento Heap): %p\n", (void *)dinamic);

        // Libera la memoria reservada en el Heap
        free(dinamic);
    }

    return EXIT_SUCCESS;
}
