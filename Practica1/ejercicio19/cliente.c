#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCKET_PATH "/tmp/my_socket"

int main(){
    int client_socket_fd = socket(AF_UNIX, SOCK_STREAM, 0);

    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strcpy(addr.sun_path, SOCKET_PATH);

    int server = connect(client_socket_fd, (struct sockaddr *) &addr, sizeof(addr));

    // codigo cliente
    int valor;
    for(int i = 0; i < 25; i++){
        recv(client_socket_fd, &valor, sizeof(valor), 0);
        valor++;
        printf("Proceso2 envía a Proceso1 el valor %d \n", valor);
        send(client_socket_fd, &valor, sizeof(valor), 0);
    }
    

    // cierro el socket
    close(client_socket_fd);
    unlink(SOCKET_PATH);

    return 0;
}