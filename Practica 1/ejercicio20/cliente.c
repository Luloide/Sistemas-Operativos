#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include <string.h> // mara el strcopy
#include<sys/socket.h> // libreria de sockets
#include <sys/un.h> // ;obreroa de Unix domain sockets

#define SOCKET_PATH "/tmp/my_socket"

int main(){
    int soc = socket(AF_UNIX, SOCK_STREAM, 0);
    // creo el address para el socket
    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strcpy(addr.sun_path, SOCKET_PATH);

    connect(soc, (struct sockaddr *) &addr, sizeof(addr));

    int posible = 3;

    printf("es %d primo?, le pregunto al servidor... \n", posible);
    send(soc, &posible, sizeof(posible), 0);

    int result;
    recv(soc, &result, sizeof(result),0);
    if(result){
        printf("Es primo! \n");
    } else{
        printf("No es primo! \n");
    }
    
    close(soc);

    return 0;
}