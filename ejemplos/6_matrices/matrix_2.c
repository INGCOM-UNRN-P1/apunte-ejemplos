/** @description: Pasaje de matrices usando VLA en parámetros (C99+) y recorrido lineal mediante cast a puntero simple (int *). */

#include <stdio.h>

// Parámetro con tamaño de columna variable (VLA): 'columnas' debe declararse antes que 'matriz'
void imprimir_matriz(int filas, int columnas, int matriz[][columnas])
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

// Aprovecha que una matriz 2D en C ocupa un bloque contiguo de memoria (row-major order)
void imprimir_matriz_2(int filas, int columnas, int matriz[][columnas])
{
    // Reinterpreta la matriz 2D como un arreglo unidimensional de filas * columnas enteros
    int *magia = (int *)matriz;
    for (int i = 0; i < filas * columnas; i++)
    {
        printf("%d ", magia[i]);
    }
}

int main()
{
    int filas = 2;
    int columnas = 3;

    int mi_matriz[2][3];

    // Llenar la matriz con datos
    for (int i = 0; i < filas; i++)
    {
        for (int j = 0; j < columnas; j++)
        {
            mi_matriz[i][j] = i;
        }
    }

    imprimir_matriz(filas, columnas, mi_matriz);
    printf("Y ahora, algo medio raro...\n");
    imprimir_matriz_2(filas, columnas, mi_matriz);

    return 0;
}