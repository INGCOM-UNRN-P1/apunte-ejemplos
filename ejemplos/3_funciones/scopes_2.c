/** @description: Ejemplo de alcance (scope), sombreado (shadowing) de variables globales en bloques anidados y variables static locales. */
#include <stdio.h>

void procedimiento();
// Variable con alcance de archivo (global); visible en procedimiento()
int variable_global = 10;

int main()
{
    // Sombra (oculta) a la variable_global dentro de main
    int variable_global = 20;
    {
        // Nuevo sombreado en bloque interno; procedimiento() sigue viendo la global (10)
        int variable_global = 30;
        procedimiento();
        printf("La variable vale %d\n", variable_global);
        {
            int variable_global = 50;
            procedimiento();
            printf("La variable vale %d\n", variable_global);
        }
    }
    printf("La variable vale %d\n", variable_global);
    procedimiento();
    return 0;
}

void procedimiento()
{
    // static persiste entre llamadas; su alcance es solo este bloque
    static int a = 0;
    {
        // Otra variable static independiente que sombra a la 'a' externa dentro de este bloque
        static int a = 10;
        printf("%d\n", a);
        a = a + 5;
    }
    // Accede a la variable_global (10) y a la 'a' del bloque exterior de procedimiento()
    printf("[procedimiento] variable vale %d - %d\n", variable_global, a);
    a = a + 1;
}
