#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

volatile int pongsig = 0;
volatile int pingsig = 0;


void manejador_sigusr1(int sig) {
    pongsig = 1;
}

void manejador_sigusr2(int sig) {
    pingsig = 1;
}


int main(void){

    pid_t pidOrZero = fork();


    if (pidOrZero < 0){
        perror("Error al crear al hijo");
        return EXIT_FAILURE;
    }

    if (pidOrZero == 0){
        
        // cambio el handler
        if (signal(SIGUSR1, manejador_sigusr1) == SIG_ERR) {
            perror("Error al registrar la señal con signal");
            return EXIT_FAILURE;
        }
    
        // ======== codigo hijo pong ===
        pongsig = 0;
        while(1){
            if (!pongsig){
                pause();
            } 
            printf("Pong!, mi pid es: %d \n", getpid());
            fflush(stdout);
            pongsig = 0;
            kill(getppid(), SIGUSR2);
        }
        
    }

    sleep(1); // asi el hijo se crea 

    
    // cambio el handler
    if (signal(SIGUSR2, manejador_sigusr2) == SIG_ERR) {
            perror("Error al registrar la señal con signal");
            return EXIT_FAILURE;
        }

    // codigo padre ping
    int hacer = 1;
    while (hacer){
        int pingpongs = 0;
        pingsig = 0;
        while (pingpongs < 3) {
            printf("Ping!, mi pid es %d \n", getpid());
            fflush(stdout);
            kill(pidOrZero, SIGUSR1);
            if (!pingsig){
                pause();
            } 
            pingsig = 0;
            pingpongs++;
        }

        printf("Otro ping pong? [y/n]: ");
        fflush(stdout);
        char msg = getchar();
        if(msg == 'n'){
            hacer = 0;
        }
        printf("\n");
    }

    kill(pidOrZero,SIGKILL);
    return EXIT_SUCCESS;
}