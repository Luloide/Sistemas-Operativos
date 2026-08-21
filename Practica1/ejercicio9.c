#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

void manejador_sigint(int sig) {
    pid_t pid = getpid();
    char mensaje[100];
    int len = snprintf(mensaje, sizeof(mensaje), "Pong! mi pid es: %d\n", (int) pid);
    write(STDOUT_FILENO, mensaje, len);
}

int main(void){

    pid_t pidOrZero = fork();

    if (pidOrZero < 0){
        perror("Error al crear al hijo");
        return EXIT_FAILURE;
    }

    if (pidOrZero == 0){
        if (signal(SIGINT, manejador_sigint) == SIG_ERR) {
            perror("Error al registrar la señal con signal");
            return EXIT_FAILURE;
        }
    
        // ======== codigo hijo pong ===
        while(1){
            
        }
        
    }
    // codigo padre ping
    int hacer = 1;
    while (hacer){
        int pingpongs = 0;
        while(pingpongs < 3){
            printf("Ping!, mi pid es %d\n", getpid());
            kill(pidOrZero, SIGINT);
            sleep(3);
            pingpongs++;
        }
        printf("Otro ping pong? [y/n]: ");
        char msg = getchar();
        if(msg == 'n'){
            hacer = 0;
        }
    }

    kill(pidOrZero,SIGKILL);
    return EXIT_SUCCESS;
}