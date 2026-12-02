/** @description: Ejemplo de pasaje de una matriz bidimensional a una función fijando la dimensión de columnas con una macro. */

#include <stdio.h>

#define FILAS 2
#define COLUMNAS 3

// Al pasar una matriz 2D como parámetro, el compilador necesita conocer el ancho de fila (COLUMNAS)
// para calcular el desplazamiento de cada fila en memoria.
void imprimir_matriz(size_t filas, size_t columnas, int matriz[][COLUMNAS])
{
    for (int i = 0; i < filas; i++)
    {
        for (int j = 0; j < columnas; j++)
        {
            printf("%d ", matriz[i][j]);
        }
        printf("\n");
    }
}

int main()
{
    int filas = FILAS;
    int columnas = COLUMNAS;

    int mi_matriz[FILAS][COLUMNAS];

    // Llenar la matriz con datos
    for (int i = 0; i < filas; i++)
    {
        for (int j = 0; j < columnas; j++)
        {
            mi_matriz[i][j] = i;
        }
    }

    imprimir_matriz(filas, columnas, mi_matriz);

    return 0;
}
