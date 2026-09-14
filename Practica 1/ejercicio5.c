#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void){


    printf("Hola soy Abraham, mi pid es: %d \n", getpid());

    // creo a homero
    pid_t pid_homero = fork();

    if (pid_homero < 0) {
        perror("Error al crear a Homero");
        return EXIT_FAILURE;
    }

    if(pid_homero == 0){
        // ========== proceso homero ==============
        printf("Hola soy Homero, mi pid es: %d y mi padre es %d \n", getpid(), getppid());

        // creo a bart
        pid_t pid_bart = fork();

        if (pid_bart < 0) {
            perror("Error al crear a Bart");
            return EXIT_FAILURE;
        }

        if( pid_bart == 0){
            // ========= proceso Bart =========
            printf("Hola soy Bart, mi pid es: %d y mi padre es %d \n", getpid(), getppid());
            printf("Bart Termina\n");
            exit(EXIT_SUCCESS);

        }

        // creo a lisa
        
        pid_t pid_lisa = fork();

        if (pid_lisa < 0) {
            perror("Error al crear a Lisa");
            return EXIT_FAILURE;
        }

        if( pid_lisa == 0){
            // ========= proceso Bart =========
            printf("Hola soy Lisa, mi pid es: %d y mi padre es %d \n", getpid(), getppid());
            printf("Lisa Termina\n");
            exit(EXIT_SUCCESS);

        }

        // creo a maggie
        
        pid_t pid_maggie = fork();

        if (pid_maggie < 0) {
            perror("Error al crear a Maggie");
            return EXIT_FAILURE;
        }

        if( pid_maggie == 0){
            // ========= proceso Bart =========
            printf("Hola soy Maggie, mi pid es: %d y mi padre es %d \n", getpid(), getppid());
            printf("Maggie Termina\n");
            exit(EXIT_SUCCESS);
        }
        
        // espero a que los hijos terminen
        waitpid(pid_bart, NULL, 0); // pongo NULL porque no me intera guardar la info de como termino
        waitpid(pid_lisa, NULL, 0);
        waitpid(pid_maggie, NULL, 0);
        printf("Homero Termina\n");
        exit(EXIT_SUCCESS);
    }

    else{
        // espero a que su hijo homero termine
        waitpid(pid_homero,NULL, 0);
        printf("Abraham Termina\n");
    }

    return EXIT_SUCCESS;
}