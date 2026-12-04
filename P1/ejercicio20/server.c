#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include <string.h> // mara el strcopy
#include<sys/socket.h> // libreria de sockets
#include <sys/un.h> // ;obreroa de Unix domain sockets


#define SOCKET_PATH "/tmp/my_socket"

enum{READ, WRITE};

// algoritmo que se fija si encuentra algun divisor en el grango
int gcdes1(int start, int stop, int num){
    
    for(int i = start; i < stop; i++){
        if (num % i == 0){
            return 1;
        }
    }
    return 0;
}

int main(){
    // creo el socket
    int server_fd = socket(AF_UNIX, SOCK_STREAM, 0);

    // creo el adress
    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strcpy(addr.sun_path, SOCKET_PATH);

    // bindeo el adress al socket
    unlink(SOCKET_PATH);
    bind(server_fd,(struct sockaddr*) &addr, sizeof(addr));\

    // asumo que como maximo se conectan 5 clientes??
    listen(server_fd, 5);

    while (1){
        printf("Servidor escuchando....\n");
        int client_fd = accept(server_fd, NULL, NULL);
        printf("Cliente conectado\n");
        
        // codigo servidor 
        int posible_primo, resultado;
        recv(client_fd, &posible_primo, sizeof(posible_primo),0);

        // creamos 3 subprocesos que calcule si es primo o no:
        // hago 3 pipes asi me comunican el resultado
        int pipe1[2]; 
        int pipe2[2];
        int pipe3[2];
        pipe(pipe1);
        pipe(pipe2);
        pipe(pipe3);

        // cierro los extremos que no uso
        close(pipe1[WRITE]);
        close(pipe2[WRITE]);
        close(pipe3[WRITE]);


        if(posible_primo > 3){

            
            int pid_primer_rango = fork();

            if (pid_primer_rango < 0){
                perror("error al crear al subproceso");
                return EXIT_FAILURE;
            }

            if(pid_primer_rango == 0){
                // codigo primer_rango
                close(pipe1[READ]);
                close(pipe2[READ]);
                close(pipe3[READ]);
                close(pipe2[WRITE]);    
                close(pipe3[WRITE]);    


            }
            int pid_seg_rango = fork();

            if (pid_seg_rango < 0){
                perror("error al crear al subproceso");
                return EXIT_FAILURE;
            }

            if(pid_seg_rango == 0){
                // codigo segundo_rango
                close(pipe1[READ]);
                close(pipe2[READ]);
                close(pipe3[READ]);
                close(pipe1[WRITE]);
                close(pipe3[WRITE]);

            }
            int pid_tercer_rango = fork();

            if (pid_tercer_rango < 0){
                perror("error al crear al subproceso");
                return EXIT_FAILURE;
            }

            if(pid_tercer_rango == 0){
                // codigo tercer_rango
                close(pipe1[READ]);
                close(pipe2[READ]);
                close(pipe3[READ]);
                close(pipe1[WRITE]);
                close(pipe2[WRITE]);


            }
         }
         else{
            if(posible_primo == 1){
                resultado = 0;
            } else {
                // es 2 o 3 
                resultado = 1;
            }   

        // notifico al cliente si es primo o no y corta coneccion
        printf("Envio resultado calculado..\n");
        send(client_fd, &resultado, sizeof(resultado),0 );

        printf("Desconecto cliente\n");
        close(client_fd);
    }
}
    return 0;
}