/** @description: Carga secuencial e impresión formateada de una matriz estática de 3x3 enteros. */

#include <stdio.h>

int main()
{
    // Matriz bidimensional de 3 filas por 3 columnas
    int numeros[3][3];
    int suma = 0;

    // Recorre por filas y columnas asignando valores consecutivos
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            numeros[i][j] = suma++;
        }
    }

    // Imprime la matriz respetando el formato tabular por filas
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            printf("|%d|\t", numeros[i][j]);
        }
        printf("\n");
    }
    return 0;
}
