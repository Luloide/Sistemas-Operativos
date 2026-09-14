#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<signal.h>

// constantes para read y write
enum{READ, WRITE};

void sigIntHandler(int sig){

}
void sigHUPHandler(int sig){

}


int main(){
    // creo el pipe
    int pipes[2];
    pipe(pipes);

    // creo al hijo
    int pid = fork();

    if(pid == 0){
        // codigo hijo
        close(pipes[READ]);

        int padre = getppid();

        // rehandlea SIGINT, SIGHUP
        signal(SIGINT ,sigIntHandler);
        signal(SIGINT ,sigHUPHandler);
    }
    // codigo padre
}