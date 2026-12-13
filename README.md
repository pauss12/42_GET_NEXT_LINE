# get_next_line - 42 Madrid

## Descripción

El objetivo de este proyecto es implementar en C la función `get_next_line`, que devuelve la siguiente línea leída de un descriptor de archivo cada vez que se la llama.

```c
char *get_next_line(int fd);
```

La línea se devuelve como una cadena terminada en `\0` e incluye el `\n`, salvo que sea la última del archivo y no lo tenga. Cuando no queda nada por leer, o si hay un error, devuelve `NULL`. Quien llama a la función debe liberar la línea con `free`.

## Funcionalidades

* Lectura línea a línea desde un descriptor de archivo o desde la entrada estándar.
* Tamaño de lectura configurable con `BUFFER_SIZE` (42 por defecto).
* Manejo de errores de lectura y de asignación de memoria.
* Solo en el bonus: varios descriptores a la vez (del 0 al 1023) con una única variable estática.

## Cómo usar

### 1. Clonar el repositorio

```bash
git clone git@github.com:pauss12/42_GET_NEXT_LINE.git gnl
cd gnl
```

### 2. Compilar y ejecutar

Cada carpeta incluye un `main` de prueba que abre archivos con nombres fijos, así que hay que crearlos antes de ejecutarlo.

#### Sin bonus

`main.c` lee `text.txt`.

```bash
cd "Sin bonus"
printf 'primera\nsegunda\n' > text.txt
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
./a.out
```

#### Con bonus

`main2.c` lee a la vez `hola`, `que` y `tal`. Desde la raíz del repositorio:

```bash
cd Bonus
printf 'uno\ndos\n' > hola
printf 'tres\n' > que
printf 'cuatro\n' > tal
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main2.c
./a.out
```

## Ejemplo de uso

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>

int	main(void)
{
	char	*line;
	int		fd;

	fd = open("archivo.txt", O_RDONLY);
	if (fd == -1)
	{
		perror("Error al abrir el archivo");
		return (1);
	}
	line = get_next_line(fd);
	while (line != NULL)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```
