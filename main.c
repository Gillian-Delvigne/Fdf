/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/20 10:38:12 by gdelvign          #+#    #+#             */
/*   Updated: 2023/11/20 22:59:42 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/fdf.h"

int	main(int argc, char const *argv[])
{
	void	*mlx;
	void	*mlx_win;
	int		fd;
	char	*line;
	char	**coord;
	int		x;
	int		y;

	x = 0;
	y = 0;
	if (argc == 2)
	{
		mlx = mlx_init();
		mlx_win = mlx_new_window(mlx, 1200, 680, "Hello world!");
		fd = open(argv[1], O_RDONLY);
		if (fd == -1)
			return (ft_printf("%s", strerror(errno)));
		while (1)
		{
			line = get_next_line(fd);
			if (line == NULL)
			{
				free(line);
				break ;
			}
			coord = ft_split(line, ' ');
			while (coord[y])
			{
				x = 0;
				while (coord[y][x])
				{
					mlx_pixel_put(mlx, mlx_win, x, y, 0xFFFFFF);
					ft_printf("%c", coord[y][x]);
					x++;
				}
				free(coord[y]);
				y++;
			}
			free(coord);
		}
		free(line);
		mlx_loop(mlx);
		close(fd);
	}
	return (0);
}

