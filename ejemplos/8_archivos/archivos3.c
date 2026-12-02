/** @description: Escritura de texto en un archivo usando fprintf con control de errores en apertura y escritura. */

#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int main()
{
    // Abre "archivo.txt" en modo escritura ("w")
    FILE *archivo = fopen("archivo.txt", "w");
    if (archivo != NULL)
    {
        // fprintf retorna la cantidad de caracteres escritos, o un valor negativo si falla
        int caracteres_escritos = fprintf(archivo, "Esto es un mensaje.");
        if (caracteres_escritos < 0)
        {
            perror("Error al escribir en el archivo");
        }
        // Libera el descriptor de archivo
        fclose(archivo);
    }
    else
    {
        perror("Error al abrir el archivo");
    }
}