#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

int main(){

    int pidChild = fork();

    if(pidChild < 0){
        perror("Error al crear a Hijo");
        return EXIT_FAILURE;
    }

    if (pidChild == 0){
        // codigo hijo
        printf("soy hijo fui creado");
        while(1){
            int dadmsg = brecieve(getppid());
            dadmsg++;
            printf("Hijo envía a Padre el valor %d,\n", dadmsg);
            bsend(getppid(), dadmsg);
        }

    } else {
        // codigo padre
        int msg = 0;
        while(1){
            printf("Padre envía a Hijo el valor %d,\n", msg);
            bsend(pidChild, msg);
            msg = brecieve(pidChild);
            msg++;
        }
        
    }


    return EXIT_SUCCESS;
}
