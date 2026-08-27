#include<stdio.h>
#include <stdlib.h>
#include <unistd.h>

// constantes para read y write
enum{READ, WRITE};

// Debe ejecutar "ls -al"
void ejecutar_hijo_1(int pipe_fd[]) {
    // cerrar extremo de lectura del pipe
    close(pipe_fd[READ]);
    // conecto el stdout al write del pipe
    dup2(pipe_fd[WRITE],STDOUT_FILENO);
    // ejecuto ls-al
    execlp("ls", "ls", "-al", NULL);
    
    // exit
    exit(EXIT_SUCCESS);
}

// Debe ejecutar "wc -l"
void ejecutar_hijo_2(int pipe_fd[]) {
    // cerrar extremo de escritura del pipe
    close(pipe_fd[WRITE]);
    // conecto el stdin al read del pipe
    dup2(pipe_fd[READ], STDIN_FILENO);
    // ejecuto wc -l
    execlp("wc", "wc", "-l", NULL);
    //exit
    exit(EXIT_SUCCESS);
}

int main(int argc, char const* argv[]) {
  // Creo los pipes
  int pipe_fd[2];
  if(pipe(pipe_fd) == -1){
    printf("fallo al crear el pipe\n");
    return EXIT_FAILURE;
  };

  // creo los hijos

  int pid_hijo1 = fork();
  
  sleep(1); // le doy tiempo para crear al hijo 1
  
  if(pid_hijo1 == -1){
    printf("fallo al crear el hijo\n");
    return EXIT_FAILURE;
  }
  if(pid_hijo1 == 0){
    // proceso del hijo 1 
    ejecutar_hijo_1(pipe_fd);
    return 0;
  }

  // creo al hijo 2 
  int pid_hijo2 = fork();

  sleep(1); // le doy tiempo para crear al hijo 2

  if(pid_hijo2 == -1){
    printf("fallo al crear el hijo\n");
    return EXIT_FAILURE;
  }
  if(pid_hijo2 == 0){
    // proceso del hijo 2
    ejecutar_hijo_2(pipe_fd);
    return 0;
  }
  // codigo del padre, el no hace nada, simplemente cierra sus pipes aca
  // padre cierra sus extremos del pipe pues no los va a usar
  close(pipe_fd[READ]);
  close(pipe_fd[READ]);

  return 0;
}