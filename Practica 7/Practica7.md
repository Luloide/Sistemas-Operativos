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
