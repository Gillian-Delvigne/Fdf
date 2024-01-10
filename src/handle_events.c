/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_events.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 15:22:16 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/10 23:12:41 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

int	transform(t_mlx_data *data)
{
	mlx_destroy_image(data->mlx, data->img.mlx_img);
	create_img(data);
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
	return (EXIT_SUCCESS);
}

void	translate(int keycode, t_mlx_data *data)
{
	if (keycode == ARROW_LEFT)
	{
		data->map.translate_x -= 5;
		transform(data);
	}
	if (keycode == ARROW_RIGHT)
	{
		data->map.translate_x += 5;
		transform(data);
	}
	if (keycode == ARROW_DOWN)
	{
		data->map.translate_y += 5;
		transform(data);
	}
	if (keycode == ARROW_UP)
	{
		data->map.translate_y -= 5;
		transform(data);
	}
}

void	rotate_z(t_point *point, double theta)
{
	double	x_new;
	double	y_new;

	x_new = point->iso[X] * cos(theta) - point->iso[Y] * sin(theta);
	y_new = point->iso[X] * sin(theta) + point->iso[Y] * cos(theta);
	point->iso[X] = x_new;
	point->iso[Y] = y_new;
}

void	rotate(int keycode, t_mlx_data *data)
{
	int	i;

	if (keycode == 13)
	{
		data->map.theta += ROT_RAD;
		i = -1;
		while (++i < data->map.length)
		{
			printf("coord before: (%f,%f)\n", data->map.points[i].iso[X], data->map.points[i].iso[Y]);
			rotate_z(&data->map.points[i], data->map.theta);
			printf("coord after: (%f,%f)\n", data->map.points[i].iso[X], data->map.points[i].iso[Y]);
		}
		transform(data);
	}
}

int	handle_key_events(int keycode, t_mlx_data *data)
{
	ft_printf("KEY : %d\n", keycode);
	if (keycode == ESC)
		close_window(data);
	if (keycode >= ARROW_LEFT && keycode <= ARROW_UP)
		translate(keycode, data);
	if (keycode == 13)
		rotate(keycode, data);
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
