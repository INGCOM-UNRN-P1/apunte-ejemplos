/** @description: Ejemplo de indirección con doble puntero (char **) para reasignar a qué cadena apunta un puntero desde una función. */

#include <stdio.h>

// Recibe la dirección de un puntero (char **) para poder modificar el puntero original del llamador
// Nota: la función está declarada como void pero contiene un 'return 10;' inválido en C estándar
void indirecto(char **doble, char **cadena)
{
    // Hace que el puntero apuntado por 'doble' apunte a la misma dirección que '*cadena'
    *doble = *cadena;
    return 10;
}

int main()
{
    char cad[] = "HolaHola";
    char otro[] = "ChauChau";

    // Punteros auxiliares que apuntan al inicio de cada arreglo
    char *a = cad;
    char *b = otro;

    printf("cad: <%s> - otro<%s>\n", cad, otro);
    // Pasa las direcciones de los punteros para modificar 'a' dentro de indirecto
    indirecto(&a, &b);
    printf("cad: <%s> - otro<%s>\n", cad, otro);
    return 0;
}
