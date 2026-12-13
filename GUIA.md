# Guía del proyecto get_next_line

## 1. Qué hace

```c
char *get_next_line(int fd);
```

Cada llamada devuelve la siguiente línea del descriptor `fd`:

- La línea incluye el `\n`, salvo que sea la última y el archivo no lo tenga.
- Devuelve `NULL` cuando no queda nada o si hay un error.
- Quien la llama tiene que hacer `free` de la línea.

Funciones externas usadas: `read`, `malloc` y `free`.

## 2. Archivos

| Archivo | Contenido |
|---|---|
| `Sin bonus/get_next_line.c` | La función y sus pasos |
| `Sin bonus/get_next_line_utils.c` | Funciones de cadenas y memoria |
| `Sin bonus/get_next_line.h` | Prototipos y `BUFFER_SIZE` |
| `Sin bonus/main.c` | Programa de prueba |
| `Bonus/*_bonus.*` | La versión para varios `fd` |
| `Bonus/main2.c` | Programa de prueba del bonus |
| `tester/` | Pruebas automáticas |

## 3. Conceptos que hay que entender

**Descriptor de archivo (`fd`).** Un número que identifica un archivo abierto. 0 es la entrada estándar, 1 la salida y 2 los errores. `open` suele devolver 3 o más.

**`read(fd, buffer, n)`.** Copia hasta `n` bytes en `buffer`. Devuelve cuántos ha leído, 0 si se ha llegado al final y -1 si hay error. No añade el `\0`.

**Variable `static`.** Dentro de una función, conserva su valor entre llamadas.

**`BUFFER_SIZE`.** Cuántos bytes pide cada `read`. Vale 42 salvo que se indique otro al compilar con `-D BUFFER_SIZE=n`.

## 4. El problema y la solución

`read` entrega bloques de tamaño fijo, que no coinciden con las líneas. Un bloque puede traer media línea o varias.

La solución:

1. Leer y acumular hasta tener un `\n` o llegar al final.
2. Devolver lo que hay hasta el `\n`.
3. Guardar el resto en la variable `static` para la próxima llamada.

## 5. Las funciones

### `get_next_line`

1. Comprueba `fd`, `BUFFER_SIZE` y que se pueda leer (`read(fd, 0, 0)`).
2. Llama a `ft_read_file` para completar lo acumulado.
3. Llama a `first_line` para sacar la línea.
4. Llama a `pass_line` para quedarse con el resto.

### `ft_read_file`

Recibe lo acumulado y lee mientras se cumpla:

```c
while (str && buffer && !ft_strchr(str, '\n') && read_bytes > 0)
```

| Condición | Significado |
|---|---|
| `str` | La cadena acumulada existe |
| `buffer` | El hueco temporal se ha reservado |
| `!ft_strchr(str, '\n')` | Todavía no hay una línea completa |
| `read_bytes > 0` | No se ha llegado al final ni ha fallado `read` |

Si falla una reserva o la lectura, libera todo y devuelve `NULL`.

### `first_line`

Cuenta hasta el `\n`, reserva ese tamaño más 2 (el `\n` y el `\0`) y copia.

### `pass_line`

Copia lo que va después del `\n` en una cadena nueva y libera la anterior. Si no hay `\n`, libera y devuelve `NULL`.

### `ft_free_join`

Une dos cadenas y libera la primera. Sin ese `free`, cada lectura perdería memoria.

### Utilidades

| Función | Qué hace |
|---|---|
| `ft_strlen` | Longitud de una cadena |
| `ft_strchr` | Busca un carácter |
| `ft_strjoin` | Une dos cadenas en una nueva |
| `ft_calloc` | Reserva memoria y la pone a cero |
| `ft_zero` | Pone a cero un bloque de memoria |

## 6. Ejemplo

Archivo `hola\nadios\n` con `BUFFER_SIZE=4`:

| Llamada | Lee | Acumulado | Devuelve | Guarda |
|---|---|---|---|---|
| 1ª | `hola`, `\nadi` | `hola\nadi` | `hola\n` | `adi` |
| 2ª | `os\n` | `adios\n` | `adios\n` | cadena vacía |
| 3ª | nada (fin) | cadena vacía | `NULL` | nada |

## 7. El bonus

Cambia una cosa importante:

```c
static char	*buffer[1024];
```

Es una sola variable `static` con un hueco por cada `fd`, así que se pueden alternar lecturas de varios archivos sin mezclarlos. Antes de acceder al array se comprueba que `fd` esté entre 0 y 1023.

## 8. Compilar y probar

Las instrucciones para compilar están en el `README.md`. Para probar todo, desde la raíz:

```bash
bash tester/run.sh
```

Comprueba varios `BUFFER_SIZE`, casos límite, fugas y Norminette. Tiene que terminar en `TODO OK`.

## 9. Preguntas típicas de corrección

**¿Por qué `BUFFER_SIZE + 1`?** Para el `\0` que se añade después de leer.

**¿Qué pasa con `BUFFER_SIZE=1`?** Funciona igual, pero con muchas más llamadas a `read`.

**¿Y con 10000000?** El buffer se reserva con `malloc`, así que no desborda la pila.

**¿Por qué no leer el archivo entero?** Hay que leer lo mínimo, y con la entrada estándar no hay un final conocido.

**¿Qué pasa si se cierra el `fd` a mitad?** `read(fd, 0, 0)` falla, se libera lo guardado y se devuelve `NULL`.

**¿Qué punto débil tiene?** Cada lectura copia toda la cadena acumulada, así que con líneas muy largas y `BUFFER_SIZE` pequeño va lento.

**¿Queda memoria sin liberar?** Si se deja de llamar antes del final del archivo, lo guardado en la variable `static` sigue reservado.

## 10. Antes de entregar

- [ ] Comprobar en el subject dónde van los archivos. Normalmente en la raíz, no en `Sin bonus/` y `Bonus/`.
- [ ] Comprobar si el README necesita secciones concretas.
- [ ] Decidir si se quitan `tester/`, los `main` y esta guía.
- [ ] Pasar `norminette` a los archivos de entrega.
