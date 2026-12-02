/** @description: Ejemplo de lectura de archivo carácter por carácter y manejo de errores con errno, strerror y perror. */

#include <errno.h>
#include <stdio.h>

#include <string.h>

int main()
{
    // Intenta abrir el archivo "lectura" en modo solo lectura ("r")
    FILE *archivo_1 = fopen("lectura", "r");
    if (archivo_1 == NULL)
    {
        // Guardamos errno inmediatamente porque otras llamadas podrían modificarlo
        int error = errno;
        // perror imprime el mensaje personalizado seguido de la descripción del error actual
        perror("Al abrir lectura");

        // strerror convierte el código numérico de errno en un texto legible
        printf("errno:%d -- %s\n", error, strerror(errno));
        error = errno;
        printf("errno:%d\n", error);
    }
    // Lee carácter por carácter hasta alcanzar el indicador de fin de archivo (EOF)
    while (!feof(archivo_1))
    {
        char c = fgetc(archivo_1);

        printf(", %c/%u", c, c);
    }
    printf("\n FIN\n");
}
