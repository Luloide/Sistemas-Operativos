#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void){
    printf("Hola soy Juan\n");
    pid_t julieta_pid = fork();

    if(julieta_pid < 0){
        perror("Error al crear a Julieta");
        return EXIT_FAILURE;
    }

    if(julieta_pid == 0){
        // codigo julieta
        printf("Hola soy Julieta\n");
        sleep(2);
        pid_t jen_pid = fork();

        if(jen_pid < 0){
            perror("Error al crear a Jennifer");
            return EXIT_FAILURE;
        }

        if(jen_pid == 0){
            // codigo jen
            printf("Hola soy Jeniffer\n");
            sleep(2);
            exit(EXIT_SUCCESS);
        }

        // continuacion codigo julieta
        sleep(3);
        exit(EXIT_SUCCESS);
    }

    // continuacion codigo juan
    sleep(2);
    wait(NULL);

    pid_t jorge_pid = fork();

    if (jorge_pid < 0){
        perror("Error al crear a Jorge");
        return EXIT_FAILURE;
    }
    if(jorge_pid == 0){
        // codigo de jorge
        printf("Hola soy Jorge\n");
        sleep(2);
        exit(EXIT_SUCCESS);
    }
    return EXIT_SUCCESS;
}