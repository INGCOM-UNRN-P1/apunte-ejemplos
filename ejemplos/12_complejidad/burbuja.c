/** @description: Implementación del algoritmo de ordenamiento burbuja (Bubble Sort) con optimización de corte temprano para demostrar complejidad temporal O(n²). */
// Ordenamiento burbuja - O(n²)
// Demuestra una complejidad temporal cuadrática

#include <stdbool.h>
#include <stdio.h>

// Ordena el arreglo de menor a mayor comparando pares adyacentes
void bubble_sort(int arreglo[], int n)
{
    // Bucle externo: controla la cantidad de pasadas sobre el arreglo
    for (int i = 0; i < n - 1; i++)
    {
        bool hubo_cambio = false;

        // En cada pasada, el elemento más grande "burbujea" al final
        // Se reduce el límite (n - i - 1) porque los últimos i elementos ya están ordenados
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arreglo[j] > arreglo[j + 1])
            {
                // Intercambio
                int temp = arreglo[j];
                arreglo[j] = arreglo[j + 1];
                arreglo[j + 1] = temp;
                hubo_cambio = true;
            }
        }

        // Optimización: si no hubo cambios, ya está ordenado
        // Esto permite alcanzar O(n) en el mejor caso (arreglo ya ordenado)
        if (!hubo_cambio)
        {
            break;
        }
    }
}

void imprimir_arreglo(int arreglo[], int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arreglo[i]);
    }
    printf("\n");
}

int main(void)
{
    int numeros[] = {64, 34, 25, 12, 22, 11, 90};
    int tamano = sizeof(numeros) / sizeof(numeros[0]);

    printf("Arreglo original: ");
    imprimir_arreglo(numeros, tamano);

    bubble_sort(numeros, tamano);

    printf("Arreglo ordenado: ");
    imprimir_arreglo(numeros, tamano);

    return 0;
}
