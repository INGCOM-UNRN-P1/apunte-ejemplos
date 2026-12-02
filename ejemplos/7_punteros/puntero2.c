/** @description: Ejemplo de punteros a función y paso de funciones como argumento (callback) a otra función. */

#include <stdio.h>

// Recibe un puntero a función que toma un int y devuelve un int, y lo aplica a cada elemento
int operar(int largo, int *arreglo, int (*func_ptr)(int))
{
    for (int i = 0; i < largo; i++)
    {
        func_ptr(arreglo[i]);
    }
    return 0;
}

// Nota: contiene el typo 'prinft' en lugar de 'printf' en el ejemplo original
int imprime(int valor)
{
    prinft("%d ", valor);
}

int suma(int a, int b)
{
    return a + b;
}

int resta(int a, int b)
{
    return a - b;
}

int main()
{
    // Declaración de un puntero a función que recibe dos int y retorna un int
    int (*funcion_ptr)(int, int);
    // Asignación de la dirección de la función 'resta'
    funcion_ptr = &resta;
    // Invocación a través del puntero a función
    int resultado = funcion_ptr(3, 5);
    printf("Resultado es =%d\n", resultado);

    return 0;
}
