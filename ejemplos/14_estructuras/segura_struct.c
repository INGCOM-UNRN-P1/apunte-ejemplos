/** @description: Demuestra la definición de structs con memoria dinámica (cadena segura) y el uso de enumeraciones (enum) con valores iniciales personalizados y typedef. */
#include <stdio.h>
#include <stdlib.h>

// Estructura que encapsula un arreglo de caracteres dinámico junto con su capacidad
typedef struct
{
    int capacidad;
    char *cadena;
} cadena_t;

// Reserva memoria tanto para la estructura como para su buffer interno
cadena_t *crear(int capacidad)
{
    cadena_t *retorno;
    retorno = (cadena_t *)malloc(sizeof(cadena_t));
    (*retorno).cadena = (char *)malloc(sizeof(char) * capacidad);
    retorno->capacidad = capacidad;
    return retorno;
}

// Libera primero el buffer interno y luego la estructura contenedora
void liberar(cadena_t *segura)
{
    free(segura->cadena);
    free(segura);
}

// Enumeración con valor inicial explícito (-10); los siguientes incrementan de a 1
enum semana
{
    LUNES = -10,
    MARTES,
    MIERCOLES,
    JUEVES,
    VIERNES,
    SABADO,
    DOMINGO
};

// Enumeración con alias mediante typedef para códigos de error
typedef enum Error
{
    ERROR_NINGUNO = 0,
    ERROR_MEMORIA = 1
} error_e;

int main()
{
    // MIERCOLES toma el valor -8 al continuar la secuencia desde LUNES = -10
    enum semana dia = MIERCOLES;
    printf("%d\n", dia);
    int numero = DOMINGO;
}
