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
El programa pide a un usuario que ingrese el largo deseado para su clave, construye dinámicamente un format string para scanf en función de ese largo, lee la clave con ese formato, y valida el par usuario/clave mediante una función externa. Si la validación es exitosa, main abre una shell de bash. Antes de pedir la clave, el proceso ya se eleva a root con setuid(0).

Variables:

- fmt[8]: array donde se arma el format string. Arranca como "%", luego en fmt[1..l] se copian los dígitos que tipeó el usuario, y al final se le pegan 's' y '\0', quedando algo como "%260s\0".
- l: cantidad de dígitos que el usuario tipeó como largo (entre 1 y 4, porque scanf(" %4s", fmt+1) lee como máximo 4 caracteres).
- max_size: unsigned char (1 byte, rango 0–255) que resulta de convertir con atoi el string de dígitos tipeado por el usuario.
- clave[max_size+1]: buffer en el stack (VLA, tamaño variable en tiempo de ejecución) donde se guarda la clave ingresada.

Condiciones para que se ejecute completamente: que clave_es_valida esté linkeada (es extern), que el binario tenga el bit SUID activado y pertenezca a root (para que setuid(0) tenga efecto real), y que se lo invoque pasando un nombre de usuario como argv[1].

Vector de ataque: el usuario controla tanto el “largo declarado” como el contenido de la clave, y el programa usa esos dos valores de forma inconsistente entre sí para dimensionar el buffer y para limitar la lectura, lo cual permite desbordar el stack.

Vulnerabilidades involucradas: 

a) Integer Overflow (truncamiento).
max_size es unsigned char (0–255), pero el usuario puede tipear hasta 4 dígitos (hasta 9999). Si el valor ingresado es ≥ 256, se trunca módulo 256:

atoi("255") = 255 → cabe exacto, max_size = 255.
atoi("256") = 256 → 256 mod 256 = 0 → max_size = 0.
atoi("300") = 300 → 300 mod 256 = 44 → max_size = 44.

El punto de quiebre está en 256

b) Buffer Overflow (stack-based), consecuencia directa de (a).
El buffer clave se dimensiona con el valor truncado (max_size), pero el scanf(fmt, clave) usa como límite el string original sin truncar que tipeó el usuario (porque fmt se construye con los caracteres crudos, no con max_size). Ejemplo: si se ingresa 256, max_size = 0 → clave tiene 1 byte, pero fmt = "%256s" le permite a scanf escribir hasta 256 bytes ahí. El resultado es un desborde del stack, capaz de pisar la dirección de retorno guardada.

c) Format String.
El contenido de fmt+1 proviene directamente del input del usuario sin validar que sean solo dígitos. Esto significa que el especificador de formato usado por scanf está parcialmente bajo control del atacante, lo cual en el peor caso habilita primitivas de lectura/escritura arbitraria de memoria más allá del simple desborde de clave.

d) Escalado de privilegios, como impacto final de explotar (a)+(b)+(c) combinado con el uso incorrecto de setuid(0).

Un detalle crítico que hace el ataque más directo: setuid(0) se ejecuta antes de pedir la clave, de forma incondicional. Esto significa que el proceso ya es root en el momento del overflow. El atacante entonces no necesita hacer que clave_es_valida devuelva true: le alcanza con pisar la dirección de retorno de validar_clave_para_usuario, para que al retornar el programa salte directamente al bloque de main que ejecuta system("/bin/bash"), saltándose por completo el if(es_valida).

Payload:

- Largo declarado: un número N ≥ 256 tal que max_size = N mod 256 dé un valor chico (por ejemplo N = 260 → max_size = 4 → clave[5], un buffer de apenas 5 bytes).

- Clave ingresada: una cadena de N bytes (el scanf acepta hasta N, porque fmt = "%260s"), compuesta por:
    - padding (relleno) hasta completar la distancia exacta entre el inicio de clave y la dirección de retorno guardada en el stack, seguido de la dirección de memoria de la instrucción que invoca system("/bin/bash") dentro de main.

De dónde sale la dirección necesaria: no se inventa ni se “adivina”. Como el atacante tiene acceso local al binario SUID vulnerable, puede desensamblarlo con objdump -d o gdb para localizar la dirección exacta del call system. La distancia exacta entre clave y la dirección de retorno tampoco es un offset fijo de compilación (porque clave es un VLA, su ubicación depende de max_size en runtime), así que también se determina empíricamente poniendo un breakpoint con gdb y observando el layout del stack en ese momento.

Impacto según los tres principios de seguridad de la información

- Integridad: se pierde de forma directa, por el buffer overflow en sí: se sobrescribe memoria del proceso (la dirección de retorno) que no debería ser modificable desde afuera del programa.

- Confidencialidad: se pierde como consecuencia de escalar a root. Con una shell de root, el atacante puede leer cualquier archivo del sistema, sin importar los permisos originales.

- Disponibilidad: también se pierde como consecuencia de tener una shell con privilegios de root: desde ahí se pueden borrar binarios del sistema, detener servicios, llenar el disco o lanzar una fork bomb. No es el overflow en sí lo que compromete la disponibilidad, sino lo que permite hacer después tener privilegios de rootUna forma de mitigar estas vulnerabilidades seria la siguiente:

```C
extern bool clave_es_valida(char* usuario, char* clave);
bool validar_clave_para_usuario(char *usuario){
    int largo;
    printf("Ingrese un largo para la clave: ");
        if (scanf("%d", &largo) != 1 || largo <= 0 || largo > MAX_CLAVE) {
            fprintf(stderr, "Largo invalido\n");
            return false;
        }
    char clave[MAX_CLAVE + 1];   // buffer fijo, no VLA
    if (fgets(clave, largo + 1, stdin) == NULL) {
        return false;
    }
    clave[strcspn(clave, "\n")] = '\0';  // saco el \n si quedó

    return clave_es_valida(usuario, clave) 
}
int main(int argc, char **argv){
    
    bool es_valida = validar_clave_para_usuario(argv[1]);
    if(es_valida) { 
        setuid(0); // estable
        system("/bin/bash");
    } else {
        setUid(get_uid());
        exit(EXIT_FAILURE);
        }
    }
```
Mitigaciones a nivel de sistema operativo
- Stack Canaries: detectarían que se pisó la zona entre clave y la dirección de retorno, abortando el programa antes de ejecutar el return secuestrado (*** stack smashing detected ***). Aclaración: si la vulnerabilidad de format string permitiera una escritura arbitraria no secuencial (tipo %n en un punto de memoria elegido), el atacante podría en teoría esquivar el canary escribiendo directamente la dirección de retorno sin pasar por encima de él.

- DEP/NX: en este caso no alcanza por sí solo. El ataque no inyecta shellcode nuevo en el stack: reutiliza código legítimo que ya es ejecutable dentro del propio binario (system("/bin/bash")), por lo que DEP no lo frena.
ASLR + PIE: es la mitigación más efectiva en este escenario. Si el binario se compila como Position Independent Executable y el sistema tiene ASLR activo, la dirección de la instrucción que llama a system cambia en cada ejecución, impidiendo que el atacante la hardcodee en el payload sin antes conseguir, por otro medio, un leak que revele la base de carga del binario.

- Principio de mínimo privilegio en permisos: en lugar de otorgar SUID root completo, podría usarse un mecanismo más granular (por ejemplo Linux capabilities) si el programa solo necesita un privilegio puntual, reduciendo el impacto de una eventual explotación exitosa.
# Ejercicio 17

```C
char MAX_SIZE = 127;
unsigned char buffer[128];
char *format = "%s %d %s\n";

char* algo_asi_si(char *cadena){
    scanf("%127s", buffer);
    printf(format, buffer, MAX_SIZE, cadena);
    return cadena;
}

char* algo_asi_no(char *cadena){
    if(strlen(cadena) > MAX_SIZE) exit(EXIT_FAILURE);
    sprintf(buffer, format, "echo" , atoi(cadena), "asi si?\n");
    system(buffer);
    return cadena;
}

int main(int argc, char **argv){
    setuid(0);
    printf(algo_asi_no(algo_asi_si(argv[1])));
}
```

Vulnerabilidades:
- Escalada de privilegio: con `setuid(0)` se le esta dando permisos de root, sin ningun sentido.
- Format string: no hay control sobre el input del usuario, puede poner cualquier caracter y ademas no se controla a cadena
