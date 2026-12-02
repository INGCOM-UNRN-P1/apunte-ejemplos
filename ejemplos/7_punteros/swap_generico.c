/** @description: Implementación de intercambio genérico (swap) con punteros void * y memcpy, más ejemplo de ámbito (scope) de variables. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <stdio.h>

#include <stdio.h>

// Variable global x
int x = 1;

// Intercambia el contenido de dos bloques de memoria de tamaño 'size' usando punteros genéricos void *
// Nota: el código original contiene caracteres Unicode (espacios de figura y signos ';'/'“') que impiden compilar sin limpiarlos.
void swap(void *a, void *b, size_t size)
{
      char *temp = malloc(size);
      memcpy(temp, a, size);
      memcpy(a, b, size);
      memcpy(b, temp, size);
      free(temp);
}

int main()
{
    int x = 2;
    {
        int x = 3;
        printf("%d ", x);
    }
    printf("%d ", x);
    {
        printf(“% d”, x);
    }
    return 0;
}
