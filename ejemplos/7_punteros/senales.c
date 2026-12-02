/** @description: Registro de un manejador de señales POSIX (SIGUSR1) pasando un puntero a función a signal(). */

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Prototipo del manejador de señal (callback que recibe el número de señal)
void handler(int codigo_senal);

int main()
{
    printf("<%ld>/<%ld>", (long)getpid(), (long)getppid());
    // Asocia la señal SIGUSR1 con la dirección de la función handler
    signal(SIGUSR1, &handler);

    while (1)
    {
        printf("A mimir por un segundo...\n");
        sleep(1);
    }
    return 0;
}

// Función invocada asincrónicamente por el sistema operativo al recibir SIGUSR1
void handler(int codigo_senal)
{
    printf("Recibimos un %d, USR\n", codigo_senal);
    // exit(1);
}
