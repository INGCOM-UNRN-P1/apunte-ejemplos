/** @description: Ejemplo de arreglo de longitud variable (VLA) y cálculo de su tamaño en bytes con sizeof (nota: inicializar un VLA con {4} no es válido en C estándar). */
#include <stdio.h>

int main()
{
    int cantidad = 0;
    printf("de que tamaño es el arreglo?\n");
    scanf("%d", &cantidad);
    // VLA (Variable Length Array): su tamaño se decide en tiempo de ejecución;
    // la inicialización con lista {4} en un VLA es inválida en C99/C11
    int arreglo[cantidad] = {4};
    printf("el tamaño es de %zu\n", sizeof(arreglo));
    // Que debiera de ser sizeof(int) * cantidad
    return 0;
}
