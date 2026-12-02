/** @description: Reinterpretación de la representación binaria de un struct de enteros uint64_t como cadena de caracteres ASCII mediante cast de puntero. */

#include <stdint.h>
#include <stdio.h>
int main()
{
    // Estructura con 4 enteros de 64 bits contiguos en memoria cuyos bytes codifican texto ASCII (en little-endian)
    struct
    {
        uint64_t a, b, c, d;
    } s = {.a = 8027420536511817038ull,
           .b = 7311146936728383086ull,
           .c = 752229920040515872ull,
           .d = 4610877184};
    // Cast de la dirección de la estructura a (char *) para imprimir sus bytes como string
    printf("%s", (char *)&s);
}
