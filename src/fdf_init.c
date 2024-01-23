/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 10:35:13 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/23 09:33:56 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

/* Initializes the data structure with NULL values for all pointers */
static void	data_init(t_mlx_data *data)
{
	data->mlx = NULL;
	data->win = NULL;
	data->map.points = NULL;
	data->map.mtx = NULL;
	data->map.colors = NULL;
	data->img.mlx_img = NULL;
	data->img.addr = NULL;
}

/* Initializes the FDF program by setting up the MLX instance 
and creating a window */
void	fdf_init(t_mlx_data *data)
{
	data_init(data);
	data->mlx = mlx_init();
	if (data->mlx == NULL)
		throw_error(ERR_MLX, data);
	data->win = mlx_new_window(data->mlx, WIN_WIDTH, WIN_HEIGHT, TITLE);
	if (data->win == NULL)
		throw_error(ERR_WIN, data);
}
