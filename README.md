*Este proyecto ha sido creado como parte del currículo de 42 por jurdiale.*

# get_next_line

## Descripción

`get_next_line` es una función en C que lee y devuelve una línea cada vez desde un file descriptor. El objetivo del proyecto es comprender y manejar correctamente las **variables estáticas** en C, así como gestionar eficientemente la memoria dinámica en lecturas parciales con buffer.

La función lee lo mínimo posible en cada llamada: en cuanto encuentra un salto de línea `\n` en el buffer acumulado, devuelve esa línea sin seguir leyendo el archivo.

Prototipo:
```c
char *get_next_line(int fd);
```

La función devuelve la línea leída (incluyendo `\n` si existe), o `NULL` si no hay más contenido o se produce un error. El llamador es responsable de liberar la memoria devuelta con `free()`.

## Instrucciones

### Compilación

El proyecto se compila con el flag `-D BUFFER_SIZE=n` para definir el tamaño del buffer de lectura. Ejemplo con buffer de 42 bytes:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

Si no se especifica `BUFFER_SIZE`, el valor por defecto definido en el header es `42`.

### Usando el Makefile

```bash
# Compilar parte obligatoria
make

# Compilar parte bonus (múltiples fd)
make bonus

# Limpiar objetos
make clean

# Limpiar todo
make fclean

# Recompilar desde cero
make re
```

### Ejemplo de uso

 
```c
/*
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("archivo.txt", O_RDONLY);
    if (fd < 0)
        return (1);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
*/

```

También funciona con `stdin` (fd = 0):

```bash
echo "hola mundo" | ./a.out
```

## Algoritmo

El algoritmo se basa en una **variable estática** que actúa como buffer acumulador entre llamadas:

1. **Acumulación**: en cada llamada se lee del fd en bloques de `BUFFER_SIZE` bytes y se concatenan al `remainder` estático hasta que se encuentra un `\n` o se agota el archivo.
2. **Extracción**: una vez hay `\n` (o fin de archivo), se extrae desde el inicio del `remainder` hasta el `\n` incluido y se devuelve como línea.
3. **Actualización**: el `remainder` se actualiza para conservar solo la parte posterior al `\n` extraído, que será el punto de partida de la siguiente llamada.

Este diseño garantiza que **nunca se lee más de lo necesario**: si el `\n` ya está en el `remainder` de la llamada anterior, no se realiza ninguna nueva llamada a `read()`.

**Parte bonus**: se usa un array estático de punteros `char *remainder[1024]` indexado por `fd`, lo que permite gestionar hasta 1024 descriptores simultáneamente con una sola variable estática.

## Recursos

- [Manual de `read(2)`](https://man7.org/linux/man-pages/man2/read.2.html) — comportamiento de read, valores de retorno y errores
- [Variables estáticas en C — cppreference](https://en.cppreference.com/w/c/language/storage_duration)
- [File descriptors — Wikipedia](https://en.wikipedia.org/wiki/File_descriptor)
- [42 Docs — get_next_line](https://harm-smits.github.io/42docs/projects/get_next_line)

### Uso de IA

Se ha utilizado IA (Claude, Anthropic) como herramienta de revisión y corrección de errores durante el desarrollo del proyecto. Concretamente para:
- Detectar y corregir bugs lógicos en las funciones `extract_line` y `update_remainder` (comparaciones de puntero vs char, condiciones invertidas, variables no inicializadas).
- Revisar tipos de retorno incorrectos (`char` vs `char *`).

El código fuente y el diseño del algoritmo son propios del autor.