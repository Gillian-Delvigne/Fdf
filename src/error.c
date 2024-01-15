/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 12:14:35 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/15 17:14:57 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

static void	free_img(t_img *img)
{
	if (!img)
		return ;
	free(img->mlx_img);
	img->mlx_img = NULL;
	free(img->addr);
	img->addr = NULL;
}

void	free_map(t_map *map)
{
	if (!map)
		return ;
	free_2d_array(map->mtx, map->rows);
	free_2d_array(map->colors, map->rows);
	free(map->points);
	map->points = NULL;
}

void	throw_error(char *s, t_mlx_data *data)
{
	free(data->mlx);
	free(data->win);
	free_map(&data->map);
	free_img(&data->img);
	ft_putendl_fd(s, 2);
	exit(EXIT_FAILURE);
}

void	throw_error_parsing(char *s, t_mlx_data *data,
char	**values, char	*line)
{
	free(data->mlx);
	free(data->win);
	free_map(&data->map);
	free_img(&data->img);
	free_values(values);
	free(line);
	ft_putendl_fd(s, 2);
	exit(EXIT_FAILURE);
}
