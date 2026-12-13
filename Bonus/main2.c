/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: paula <paulamendezsv@gmail.com>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/10/05 18:26:46 by pmendez-          #+#    #+#             */
/*   Updated: 2025/03/31 01:03:05 by paula            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "get_next_line_bonus.h"

void	ft_leaks(void)
{
	system("leaks a.out");
}

static void	print_line(int fd, char *name, int i)
{
	char	*line;

	line = get_next_line(fd);
	printf("%s =>> line [%02d]: %s\n", name, i, line);
	free(line);
}

int	main(void)
{
	int	fd;
	int	fd1;
	int	fd2;
	int	i;

	i = 1;
	fd = open("hola", O_RDONLY);
	fd1 = open("que", O_RDONLY);
	fd2 = open("tal", O_RDONLY);
	if (fd < 0 || fd1 < 0 || fd2 < 0)
		return (0);
	while (i < 9)
	{
		print_line(-1, "Fichero ", i);
		print_line(fd, "Fichero 1", i);
		print_line(fd1, "Fichero 3", i);
		print_line(fd2, "Fichero 2", i);
		i++;
	}
	close(fd);
	close(fd1);
	close(fd2);
	return (0);
}
