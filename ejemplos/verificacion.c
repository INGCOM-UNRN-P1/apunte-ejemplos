/** @description: Calcula la suma de los elementos de la diagonal principal de una matriz cuadrada de dimensión fija DIM. */
#include <stdio.h>

#define DIM 3

// La función recibe la matriz y su dimensión
// Recorre los elementos en O(n) sumando únicamente matriz[i][i]
int sumar_diagonal_principal(int matriz[][DIM], int dimension)
{
    int suma = 0;
    for (int i = 0; i < dimension; i++)
    {
        suma = suma + matriz[i][i];
        // Accedemos solo a los elementos donde fila == columna
    }
    return suma;
}

int main()
{
    // Matriz cuadrada de 3x3 cuya diagonal principal es 10 + 20 + 30 = 60
    int matriz_cuadrada[DIM][DIM] = {{10, 2, 3}, {4, 20, 6}, {7, 8, 30}};

    int suma = sumar_diagonal_principal(matriz_cuadrada, DIM);
    printf("La suma de la diagonal principal es: %d\n", suma);

    return 0;
}