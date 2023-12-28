/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 12:32:38 by gdelvign          #+#    #+#             */
/*   Updated: 2023/12/28 13:37:39 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

void	map_init(const char *file, t_mlx_data *data)
{
	int			fd;
	char		*line;

	fd = open(file, O_RDONLY);
	if (fd == -1)
		throw_error(ERR_OPEN);
	data->map.rows = 0;
	while (1)
	{
		line = get_next_line(fd);
		if (line == NULL)
			break ;
		if (line != NULL && line[0] != '\n')
		{
			data->map.rows++;
			free(line);
		}
	}
	close(fd);
	data->map.z_scale = 1;
	data->map.mtx = (int **)malloc((data->map.rows) * sizeof(int *));
	data->map.colors = (int **)malloc((data->map.rows) * sizeof(char *));
	if (!data->map.mtx || !data->map.colors)
		throw_error(ERR_MEM);
}
