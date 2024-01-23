/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_events.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 15:22:16 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/23 09:45:26 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

/* Applies transformations to the map and restarts the drawing loop */
int	transform(t_mlx_data *data)
{
	set_black(data);
	if (mlx_loop_hook(data->mlx, &draw, data))
		return (close_window(data));
	return (EXIT_SUCCESS);
}

/* Closes the MLX window and frees all allocated resources */
int	close_window(t_mlx_data *data)
{
	mlx_destroy_image(data->mlx, data->img.mlx_img);
	mlx_destroy_window(data->mlx, data->win);
	free_map(&data->map);
	free(data->mlx);
	exit(EXIT_SUCCESS);
}

static void	handle_rotations(int keycode, t_mlx_data *data)
{
	if (keycode == ROT_X_F)
		data->map.theta_x += ROT_RAD;
	if (keycode == ROT_X_B)
		data->map.theta_x -= ROT_RAD;
	if (keycode == ROT_Y_F)
		data->map.theta_y += ROT_RAD;
	if (keycode == ROT_Y_B)
		data->map.theta_y -= ROT_RAD;
	transform(data);
}

/* Handles rotations of the map based on key press events */
int	handle_key_events(int keycode, t_mlx_data *data)
{
	if (keycode == ESC)
		close_window(data);
	if (keycode >= ARROW_LEFT && keycode <= ARROW_UP)
		translate(keycode, data);
	if (is_valid_key(keycode))
		handle_rotations(keycode, data);
	if (keycode == ALL_DEFAULT)
	{
		map_params(data);
		transform(data);
	}
	if (keycode == 69)
	{
		data->map.z_scale++;
		transform(data);
	}
	if (keycode == 78)
	{
		data->map.z_scale--;
		transform(data);
	}
	return (EXIT_SUCCESS);
}

/* Handles key events for zoom */
int	handle_mouse_events(int button, int x, int y, t_mlx_data *data)
{
	(void)x;
	(void)y;
	if (button == ZOOM_OUT)
	{
		if (data->map.zoom > 1)
			data->map.zoom -= ZOOM_STEP;
		transform(data);
	}
	if (button == ZOOM_IN)
	{
		data->map.zoom += ZOOM_STEP;
		transform(data);
	}
	if (button == Z_DEFAULT)
	{
		data->map.zoom = 1;
		transform(data);
	}
	return (EXIT_SUCCESS);
}
