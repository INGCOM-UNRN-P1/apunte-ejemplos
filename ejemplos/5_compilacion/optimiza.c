/** @description: Ejemplo de código muerto (inalcanzable) para observar cómo el compilador lo elimina al optimizar. */

#include <stdio.h>

int funcion()
{
    // Retorno inmediato: todo el código posterior en esta función es inalcanzable (dead code)
    return 0;
    for (int i = 0; i < 10; i++)
    {
        printf("%d, ", i);
    }
}

int main(int argc, char *argv[])
{
    printf("Hola mundo C. \n");
    return 0;
}
