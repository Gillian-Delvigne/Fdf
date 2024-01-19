/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 12:14:35 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/19 14:22:07 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

static void	free_img(t_mlx_data *data, t_img *img)
{
	if (img->mlx_img)
	{
		mlx_destroy_image(data->mlx, img->mlx_img);
		img->mlx_img = NULL;
		img->addr = NULL;
	}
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
	if (data->win)
		mlx_destroy_window(data->mlx, data->win);
	free_map(&data->map);
	free_img(data, &data->img);
	free(data->mlx);
	ft_putendl_fd(s, 2);
	exit(EXIT_FAILURE);
}

void	throw_error_parsing(char *s, t_mlx_data *data,
char	**values, char	*line)
{
	if (data->win)
		mlx_destroy_window(data->mlx, data->win);
	free_map(&data->map);
	free_img(data, &data->img);
	free_values(values);
	free(line);
	free(data->mlx);
	ft_putendl_fd(s, 2);
	exit(EXIT_FAILURE);
}
