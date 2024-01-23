/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 12:32:38 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/23 09:50:50 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

/* Initializes default parameters for the map */
void	map_params(t_mlx_data *data)
{
	data->map.z_scale = 1;
	data->map.zoom = 1;
	data->map.translate_x = 0;
	data->map.translate_y = 0;
	data->map.theta_x = 0;
	data->map.theta_y = 0;
}

/* Initializes the map structure by setting its dimensions 
and default parameters */
void	map_init(const char *file, t_mlx_data *data)
{
	int			fd;
	char		*line;

	fd = open(file, O_RDONLY);
	if (fd == -1)
		throw_error(ERR_OPEN, data);
	data->map.rows = 0;
	while (1)
	{
		line = get_next_line(fd);
		if (line == NULL)
			break ;
		if (line != NULL && line[0] != '\n')
			data->map.rows++;
		free(line);
	}
	close(fd);
	map_params(data);
	data->map.mtx = (int **)malloc((data->map.rows) * sizeof(int *));
	data->map.colors = (int **)malloc((data->map.rows) * sizeof(char *));
	if (!data->map.mtx || !data->map.colors)
		throw_error(ERR_MEM, data);
}
