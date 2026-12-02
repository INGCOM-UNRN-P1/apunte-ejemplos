/** @description: Apertura de archivo en modo escritura, verificación de puntero NULL con perror y cierre con fclose. */

#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int main()
{
    int valor = 0;
    // Abre o crea "archivo.txt" en modo escritura ("w")
    FILE *archivo = fopen("archivo.txt", "w");
    scanf("%d", &valor);
    // Verifica si fopen falló al abrir/crear el archivo
    if (archivo == NULL)
    {
        perror("fopen() fallo");
    }
    else
    {
        // Siempre cerrar el flujo cuando termina de usarse
        fclose(archivo);
    }
}
