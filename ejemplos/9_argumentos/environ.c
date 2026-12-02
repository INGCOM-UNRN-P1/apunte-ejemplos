/** @description: Acceso e impresión de las variables de entorno del proceso mediante el tercer parámetro envp de main. */

#include <stdio.h>

// envp es un arreglo de cadenas terminado en NULL con las variables de entorno (CLAVE=VALOR)
int main(int argc, char *argv[], char *envp[])
{
    printf("Variables de entorno:\n");

    // Itera hasta encontrar el puntero centinela NULL
    for (int i = 0; envp[i] != NULL; i++)
    {
        printf("%s\n", envp[i]);
    }

    return 0;
}
