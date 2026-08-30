#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include <string.h> // mara el strcopy
#include<sys/socket.h> // libreria de sockets
#include <sys/un.h> // ;obreroa de Unix domain sockets


#define SOCKET_PATH "/tmp/my_socket"

int main(){
    // proceso servidor
    int server_socket_fd = socket(AF_UNIX, SOCK_STREAM, 0);

    // creo el address para el socket
    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strcpy(addr.sun_path, SOCKET_PATH);

    // bindeo el address al socket
    unlink(SOCKET_PATH);
    bind(server_socket_fd, (struct sockaddr *) &addr, sizeof(addr));

    
    listen(server_socket_fd, 5);
    
    printf("Servidor esperando...\n");

    int client_fd = accept(server_socket_fd, NULL, NULL);

    printf("Servidor conectado al cliente\n");

    // codigo servidor 
    int valor = 0;
    for(int i = 0; i < 25; i++){
        send(client_fd , &valor, sizeof(valor), 0); // supuestamente si las flags son 0 es equivalente al write segun el manual
        printf("Proceso1 envía a Proceso2 el valor %d\n", valor);
        //sleep(1);
        recv(client_fd, &valor, sizeof(valor),0);
        valor++;
    }

    // cierro el socket
    close(client_fd);
    close(server_socket_fd);
    unlink(SOCKET_PATH);

    return 0;

}