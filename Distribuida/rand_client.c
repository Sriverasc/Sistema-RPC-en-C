/*
 * Cliente para el programa RAND_PROG
 */

#include <stdio.h>
#include <stdlib.h>
#include "rand.h"

void
rand_prog_1(char *host, double semilla, int iteraciones)
{
    CLIENT *clnt;
    char **result_1;
    double inicializa_random_1_arg = semilla;
    double *result_2;

#ifndef DEBUG
    clnt = clnt_create(host, RAND_PROG, RAND_VERS, "udp");
    if (clnt == NULL) {
        clnt_pcreateerror(host);
        exit(1);
    }
#endif /* DEBUG */

    printf("Cliente: Llamando a inicializa_random_1 con semilla %.2f...\n", inicializa_random_1_arg);
    result_1 = inicializa_random_1(&inicializa_random_1_arg, clnt);
    if (result_1 == (char **) NULL) {
        clnt_perror(clnt, "call failed");
    } else {
        printf("Cliente: Respuesta del servidor -> %s\n", *result_1);
    }

    printf("Cliente: Solicitando %d números aleatorios...\n", iteraciones);
    for (int i = 0; i < iteraciones; i++) {
        result_2 = obtiene_siguiente_random_1(NULL, clnt);
        if (result_2 == (double *) NULL) {
            clnt_perror(clnt, "call failed");
        } else {
            printf("Cliente: Número aleatorio %d -> %f\n", i + 1, *result_2);
        }
    }

#ifndef DEBUG
    clnt_destroy(clnt);
#endif /* DEBUG */
}

int
main(int argc, char *argv[])
{
    char *host;
    double semilla;
    int iteraciones;

    if (argc < 4) {
        fprintf(stderr, "Uso: %s server_host semilla iteraciones\n", argv[0]);
        exit(1);
    }

    host = argv[1];
    semilla = atof(argv[2]);
    iteraciones = atoi(argv[3]);

    rand_prog_1(host, semilla, iteraciones);
    return 0;
}
