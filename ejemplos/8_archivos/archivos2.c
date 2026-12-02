/** @description: Demostración de fallo al abrir un archivo en modo escritura e inspección del código errno con strerror y perror. */

#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int main()
{
    strtonum();
    // Intenta abrir "sololectura.txt" para escritura; si no tiene permisos fallará
    FILE *archivo = fopen("sololectura.txt", "w");
    if (archivo == NULL)
    {
        // Muestra el código numérico de error (errno) y su descripción textual
        printf("%d - %s\n", errno, strerror(errno));
        perror("fopen() fallo");
    }
    else
    {
        // Cierra el archivo si la apertura fue exitosa
        fclose(archivo);
    }
}
