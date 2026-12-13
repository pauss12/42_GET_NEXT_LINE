/* Tester de get_next_line. Se compila y lanza con: bash tester/run.sh */
#ifdef BONUS
# include "get_next_line_bonus.h"
#else
# include "get_next_line.h"
#endif
#include <signal.h>
#include <string.h>

static int	g_fallos = 0;

static void	resultado(const char *nombre, int ok)
{
	printf("  %s  %s\n", ok ? "OK" : "KO", nombre);
	fflush(stdout);
	g_fallos += !ok;
}

/* Crea un archivo con ese contenido y lo abre para lectura */
static int	archivo(const char *nombre, const char *contenido)
{
	FILE	*f;

	f = fopen(nombre, "w");
	fputs(contenido, f);
	fclose(f);
	return (open(nombre, O_RDONLY));
}

/* Pide una linea y la compara con la esperada (NULL = no quedan) */
static int	siguiente(int fd, const char *esperada)
{
	char	*linea;
	int		ok;

	linea = get_next_line(fd);
	if (linea == NULL || esperada == NULL)
		ok = (linea == NULL && esperada == NULL);
	else
		ok = (strcmp(linea, esperada) == 0);
	free(linea);
	return (ok);
}

static void	caso(const char *nombre, const char *contenido,
		const char **lineas)
{
	int	fd;
	int	ok;
	int	i;

	fd = archivo("caso.txt", contenido);
	ok = 1;
	i = 0;
	while (lineas[i])
		ok &= siguiente(fd, lineas[i++]);
	ok &= siguiente(fd, NULL);
	ok &= siguiente(fd, NULL);
	close(fd);
	resultado(nombre, ok);
}

static void	casos_archivo(void)
{
	static char	larga[10002];

	memset(larga, 'x', 10000);
	larga[10000] = '\n';
	caso("archivo vacio", "", (const char *[]){NULL});
	caso("solo un salto de linea", "\n", (const char *[]){"\n", NULL});
	caso("un caracter sin salto", "a", (const char *[]){"a", NULL});
	caso("varias lineas", "uno\ndos\n",
		(const char *[]){"uno\n", "dos\n", NULL});
	caso("ultima linea sin salto", "uno\ndos",
		(const char *[]){"uno\n", "dos", NULL});
	caso("lineas vacias seguidas", "\n\n\n",
		(const char *[]){"\n", "\n", "\n", NULL});
	caso("linea de 10000 caracteres", larga,
		(const char *[]){larga, NULL});
}

static void	bloqueado(int s)
{
	(void)s;
	write(1, "  KO  se queda bloqueado leyendo de mas\n", 40);
	_exit(1);
}

/* El pipe sigue abierto: si lee de mas, se bloquea */
static void	casos_especiales(void)
{
	int	p[2];
	int	fd;
	int	ok;

	resultado("fd -1", siguiente(-1, NULL));
	resultado("fd que no esta abierto", siguiente(900, NULL));
	resultado("fd enorme", siguiente(5000, NULL));
	fd = archivo("caso.txt", "uno\ndos\n");
	ok = siguiente(fd, "uno\n");
	close(fd);
	resultado("fd cerrado a mitad de lectura", ok && siguiente(fd, NULL));
	pipe(p);
	write(p[1], "a\nb\n", 4);
	signal(SIGALRM, bloqueado);
	alarm(2);
	ok = siguiente(p[0], "a\n");
	ok &= siguiente(p[0], "b\n");
	alarm(0);
	close(p[1]);
	ok &= siguiente(p[0], NULL);
	close(p[0]);
	resultado("pipe abierto (como stdin)", ok);
}

#ifdef BONUS

static void	casos_bonus(void)
{
	int	a;
	int	b;
	int	c;
	int	ok;

	a = archivo("a.txt", "a1\na2\n");
	b = archivo("b.txt", "b1\nb2\n");
	c = archivo("c.txt", "c1\nc2\n");
	ok = siguiente(a, "a1\n");
	ok &= siguiente(b, "b1\n");
	ok &= siguiente(c, "c1\n");
	ok &= siguiente(a, "a2\n");
	ok &= siguiente(b, "b2\n");
	ok &= siguiente(c, "c2\n");
	ok &= siguiente(a, NULL) && siguiente(b, NULL) && siguiente(c, NULL);
	close(a);
	close(b);
	close(c);
	resultado("tres fd intercalados", ok);
}
#else

static void	casos_bonus(void)
{
}
#endif

int	main(void)
{
	casos_archivo();
	casos_especiales();
	casos_bonus();
	return (g_fallos != 0);
}
