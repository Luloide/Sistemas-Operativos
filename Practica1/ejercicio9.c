#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

void manejador_sigusr1(int sig) {
    pid_t pid = getpid();
    char mensaje[100];
    int len = snprintf(mensaje, sizeof(mensaje), "Pong! mi pid es: %d\n", (int) pid);
    write(STDOUT_FILENO, mensaje, len);
    kill(getppid(), SIGUSR2);
}

void manejador_sigusr2(int sig) {
    //pid_t pid = getpid();
    //char mensaje[100];
    //int len = snprintf(mensaje, sizeof(mensaje), "Ping! mi pid es: %d\n", (int) pid);
    //write(STDOUT_FILENO, mensaje, len);
}

int main(void){

    pid_t pidOrZero = fork();

    if (pidOrZero < 0){
        perror("Error al crear al hijo");
        return EXIT_FAILURE;
    }

    if (pidOrZero == 0){
        if (signal(SIGUSR1, manejador_sigusr1) == SIG_ERR) {
            perror("Error al registrar la señal con signal");
            return EXIT_FAILURE;
        }
    
        // ======== codigo hijo pong ===
        while(1){
            pause();
        }
        
    }
    // codigo padre ping
    if (signal(SIGUSR2, manejador_sigusr2) == SIG_ERR) {
            perror("Error al registrar la señal con signal");
            return EXIT_FAILURE;
        }

    int hacer = 1;
    while (hacer){
        int pingpongs = 0;

        sigset_t bloqueadas;
        sigset_t espera;
        sigemptyset(&bloqueadas);
        sigaddset(&bloqueadas, SIGUSR2);
        sigprocmask(SIG_BLOCK, &bloqueadas, NULL);

        sigemptyset(&espera);

       
        while (pingpongs < 3) {
            printf("Ping!, mi pid es %d\n", getpid());
            kill(pidOrZero, SIGUSR1);

            sigsuspend(&espera);

            pingpongs++;
        }

        printf("Otro ping pong? [y/n]: ");
        fflush(stdout);
        char msg = getchar();
        if(msg == 'n'){
            printf("\n");
            hacer = 0;
        }
    }

    kill(pidOrZero,SIGKILL);
    return EXIT_SUCCESS;
}