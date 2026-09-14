#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>

// constantes para read y write
enum{READ, WRITE};

int main(){
    // primero creo el pipe
    // Creo los pipes
    int pipe_fd_padre_a_hijo [2];
    if(pipe(pipe_fd_padre_a_hijo) == -1){
        printf("fallo al crear el pipe\n");
        return EXIT_FAILURE;
    };

    int pipe_fd_hijo_a_padre [2];
    if(pipe(pipe_fd_hijo_a_padre) == -1){
        printf("fallo al crear el pipe\n");
        return EXIT_FAILURE;
    };


    // creo al hijo 
    int pidChild = fork();

    if(pidChild < 0){
        perror("Error al crear a Hijo");
        return EXIT_FAILURE;
    }

    if (pidChild == 0){
        // codigo hijo
        // primero que nada cerrar lo que no uso de los pipes
        close(pipe_fd_padre_a_hijo[WRITE]);
        close(pipe_fd_hijo_a_padre[READ]);

        printf("soy hijo fui creado");
        while(1){
            
            // aca deberia de leer el pipe y esperar a que reciba algo
            int dadmsg;
            read(pipe_fd_padre_a_hijo[READ], &dadmsg, sizeof(dadmsg));
            dadmsg++;
            printf("Hijo envía a Padre el valor %d,\n", dadmsg);
            // enviar via pipe al padre
            write(pipe_fd_hijo_a_padre[WRITE], &dadmsg, sizeof(dadmsg));
        }

    } else {
        // codigo padre
        // primero que nada cerrar lo que no uso de los pipes
        close(pipe_fd_padre_a_hijo[READ]);
        close(pipe_fd_hijo_a_padre[WRITE]);
        int msg = 0;
        while(1){
            printf("Padre envía a Hijo el valor %d,\n", msg);
            // enviar por el pipe
            write(pipe_fd_padre_a_hijo[WRITE], &msg, sizeof(msg));
            // deberia esperar a recibir algo via pipe
            read(pipe_fd_hijo_a_padre[READ],&msg,sizeof(msg));
            msg++;
        }
        
    }


    return EXIT_SUCCESS;
}
