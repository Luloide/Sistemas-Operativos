#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void system2(const char *arg){
    execl("/bin/sh",// aca digo que programa quiero ejecutar, yo lo que quiero es ejecutar la shell (que esta en bin y se llama sh)
         "sh",  // argv[0] = "sh"
         "-c", // argv[1] = -c que significa lo que viene despues es un comando a interpretar y ejecutar
          arg, // argv[2] = el comando que queremos ejecutar 
          (char *) NULL); // esto indica que aca terminan los argumentos
}

int main(void){

    system2("echo Hola, S0");
    return EXIT_SUCCESS;
}