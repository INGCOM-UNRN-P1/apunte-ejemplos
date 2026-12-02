/** @description: Demostración de desbordamiento de búfer (buffer overflow) al usar memset con un tamaño mayor al arreglo. */

#include <stdio.h>
#include <string.h>

int main()
{
    // Cadena en el stack de 23 bytes (22 caracteres + terminador '\0')
    char str[] = "ghghghghghghghghghghgh";
    puts(str);
    // PELIGRO: escribe 35 bytes ('a') excediendo la capacidad de str y pisando memoria contigua (sin '\0')
    memset(str, 'a', 35);
    puts(str);
    return 0;
}
