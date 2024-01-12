/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_events.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 15:22:16 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/12 16:54:46 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

static void	set_black(t_mlx_data *data)
{
	int	x;
	int	y;

	x = 0;
	while (x < WIN_WIDTH)
	{
		y = 0;
		while (y < WIN_HEIGHT) 
		{
			img_pix_put(&data->img, x, y, 0);
			y++;
		}
		x++;
	}
}

int	transform(t_mlx_data *data)
{
	mlx_clear_window(data->mlx, data->win);
	set_black(data);
	if (mlx_loop_hook(data->mlx, &draw, data))
		return (close_window(data));
	return (EXIT_SUCCESS);
}

int	close_window(t_mlx_data *data)
{
	mlx_destroy_image(data->mlx, data->img.mlx_img);
	mlx_destroy_window(data->mlx, data->win);
	free_map(&data->map);
	free(data->mlx);
	exit(1);
}

void	handle_rotations(int keycode, t_mlx_data *data)
{
	if (keycode == ROT_X_F)
		data->map.theta_x += ROT_RAD;
	if (keycode == ROT_X_B)
		data->map.theta_x -= ROT_RAD;
	if (keycode == ROT_Y_F)
		data->map.theta_y += ROT_RAD;
	if (keycode == ROT_Y_B)
		data->map.theta_y -= ROT_RAD;
	if (keycode == ROT_Z_F)
		data->map.theta_z += ROT_RAD;
	if (keycode == ROT_Z_B)
		data->map.theta_z -= ROT_RAD;
	transform(data);
}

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

int	handle_mouse_events(int button, int x, int y, t_mlx_data *data)
{
	if (button == ZOOM_OUT)
	{
		if (data->map.zoom > 1)
		{
			data->map.zoom -= ZOOM_STEP;
			ft_printf("ZOOM OUT : %d\n", data->map.zoom);
		}
		transform(data);
	}
	if (button == ZOOM_IN)
	{
		data->map.zoom += ZOOM_STEP;
		ft_printf("ZOOM IN : %d\n", data->map.zoom);
		transform(data);
	}
	if (button == Z_DEFAULT)
	{
		data->map.zoom = 1;
		transform(data);
	}
	if (button == 1)
		ft_printf("clicked (%d, %d)\n", y, x);
	return (EXIT_SUCCESS);
}
