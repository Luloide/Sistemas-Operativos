# Ejercicio 1
a) puede computar el hash y validar si ese dato es igual al hash guardado
b) la probabilidad de colision de una funcion hash de 64 bits con resultados bien distribuidos va a ser 1/2(64) ya que como el resultadod el hash es de 64 bits hay 2^64 posibilidades y si todos tienen la misma probabilidad de aparecer
c) no se me ocurre como hacer la cuenta pero va a ser un montonnn
d) si conocemos la longitud de la contraseña y ademas sabemos la candida de dijitos a probar, podemos decifrar la contraseña utilizando fuerza bruta, probando combinaciones computando el hash y verificand, osea tenemos 37^6 posibilidades 2,565,726,409 (mucho menos que en el hash), y si probamos mil millones de contraseñas por minuto demorariamos aproximadamente 2.5 segundos.

# Ejercicio 2
TODO

# Ejercicio 3
a) el problema radica en no limitar el input posible para nombre, segun el codigo este es de longitud de 79 caracteres, al hacer gets, no de limita el input, haciendo que un usuario malicioso pueda al escribir un input de mas de 80 caracteres generar un buffer overflow.

b) al poner un input mas grande, el usuario podria reescribir variables y direcciones de memoria que no son del programa, ya que como las variables locales son pusheadas al stack, al sobreescribir podria pisar algo guardado en este.

c) Si, pues el overflow podria llegar a reescribir la variable de retorno de saludo, lo que si no puede sobreesribir las direccionesd e retorno de printf() o gets() pues estas corresponden a sus respectivas llamadas y marcos de ejecución

d) si se elimina el segundo printf no se soluciona el problema, la forma de solucionarlo es usar scanf("%79s", nombre) o hacer fgets(nombre, sizeof(nombre), stdin)

# Ejercicio 4
a) el probmema radica en los fgets(), al hacer estos utiliza sizeof(user) en vez de user.name o user.pass en ambos casos, esto genera que se puedan escribir 62 bytes en vez de 32 haciendo que se pueda hacer un buffer overflow.

![](image.png)


b) Para logearse como admin sin saber la contraseña, cuando nos promptea el nombre ponemos admin y cuando nos pide la password lo que hacemos es escribir la password dos veces, así nos aprovechamos del buffer overflow para pisar la realpass en el stack.

# Ejercicio 5
TODO

# Ejercicio 6
a) Si, en IEEE-754 exite la representacion de NaN (not a number) el cual al pasar por todas estas asertions va a dar false, haciendo que llegue al assert.

b) no, no seria seguro ya que como vimos, si por alguna razon se usa nan como parametro no pasa las assertions y devuelve 0

# Ejercicio 7
todo

# Ejercicio 8
a) podemos mandar como dir "; cat ext/passwd"
b) puedo usar "; cat ext/passwd
c) uso un pipe "| cat ext/passwd
d)
```C
#define BUF_SIZE 1024

int es_seguro(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        char c = str[i];
        if (!isalnum(c) && c != '/' && c != '.' && c != '-' && c != '_'&& c != "|") {
            return 0; 
        }
    }
    return 1;
}

void wrapper_ls(const char * dir) {
    char cmd[BUF_SIZE];
    if(es_seguro(dir)){
        snprintf(cmd, BUF_SIZE-1, "ls %s", dim_sanitized);
        system(cmd);
    }
}
```

# Ejercicio 9

# Ejercicio 11
a) el problema surge de no validar correctamente el imput del usuario, ya que al pasarle a printf el nombre, se podria formatear el string usando por ejemplo %s el cual hace que el input string referencia string pointers que va a buscar al stack haciendo que se pueda acceder a memoria no permitida o que crashee.
b) El usuario podria controlar el stack y registros usando por ejemplo %x o %p, y acceder a direcciones de memoria usando %n
c) Es posible, como dije al usar %n puede aceder a algun puntero del stack, tomando este orden de ejecucion podria reescribir alguna llamada del prinf anterior
d) no, no se soluciona el problema de seguridad, pues la vulnerabilidad se mantiene al poner un exit() justo despues de la linea printf(nombre), la linea vulnerable.

# Ejercicio 12
No, pues con el printf seguimos manteniendo el mismo problema del ejercicio anterior, al no validar correctamente el input, el nombre podria tener % de formateo, pudiendo acceder a memornia no debida.
Por otro lado se nos agrega tambien la vulnerabilidad de buffer overflow, ya que al hacer gets(nombre) el ussuario podria escribir mas de 80 bytes, reescribiendo parte del stack si quiere. 

# Ejercicio 13
todo

# Ejercicio 14
la linea `gets(leo)` tiene la vunerabilidad de buffer overflow, con lo cual podria poner como input algo mayor a 80 y reescribir el stack, con la idea de sobreescribir la direccion de memoria donde el sistema operativo registra el punteo al handler de excepciones, asi cuando ocurre una excepcion al haber sobreescrito el puntero al handler el sistema redirige automaticamente el flujo de ejecucion hacia el puntero que escribi, sin necesidad de que la funcion leoysalgo ejecute un ret clasico. 

# Ejercicio 15
1. Para poder ejecutar la linea `usuario_habilitado("/etc/shadow", nombre_usuario, imprimir)` se debe de poder leer el archivo "/text/shadow" por lo cual se necesita tener el bit de SUID (set user id) de root para hacerlo.  
2. 
  - Al usra sbprintf tenemos una vulnetadbilida de format string, ya que al pasarle directamente el valor imprimir, sin chequear previamente que no tenga % que generen un formateo que reescriba cosas.
  - al usar malloc(tam)imprimir+5 * sizeof(chr) y el uso de sprintf si el parametro esta mal controlado puede dar problemas de buffer overflow. 
3.
- para la primera vulnerabilidad podria pasarle por imprimir como "%n%n" a ver si puedo escribir algo en la pila.
- para la segunda vulnerabilidad podria pasar un parametro imprimir mas grande que tam_imprimir genera un buffer overflow

4. Los tres requisitos fundamenteales de la seguraidad de la informacion son:
- confidencialidad
- disponibilidad
- integridad

la vulnerabilidad de escalado de privilegios compromete la condifencialidad ya que permite acesso para sujetos no autorizados y la vulnerabilidad de buffer overflow compromente la integridad ya que podria reescribir datos y disponibilidad ya que podria acceder oportunamente a informacion

5.
Para lo que refiere a escalado de privilejio, lo mejor es aplicar el principio del minimo privilejio: por lo cual despues de obtener la contraseña, le bajo los privilegios a usuario
Para el buffer overflow podria agregar un chequeo de tamanos entre el imprimir y el tam_imprimir
```C
void imprimir_habilitado(const char *nombre_usuario, const char* clave,const char * imprimir, int tam_imprimir) { 
    if(strlen(imprimir) != tam_imprimir){
      return -1
    }
    char *cmd = malloc(tam_imprimir+5 * sizeof(char));
    if (cmd == NULL)
      exit(1);
    setuid(0)
    if (usuario_habilitado("/etc/shadow", nombre_usuario, clave)) {
        setuid(getuid()); // bajo los privilegios 
      snprintf(cmd, tam_imprimir+4, "echo %s", imprimir);
      system(cmd);
    } else {
        setuid(getuid())
      printf("El usuario o clave indicados son incorrectos.");
      assert(-1);
      }
}
```
# Ejercicio 16
