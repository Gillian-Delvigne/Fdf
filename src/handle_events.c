/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_events.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 15:22:16 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/10 16:37:42 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

int	translate(t_mlx_data *data)
{
	mlx_destroy_image(data->mlx, data->img.mlx_img);
	create_img(data);
	if (mlx_loop_hook(data->mlx, &draw, data))
		return (close_window(data));
	return (EXIT_SUCCESS);
}

int	zoom(t_mlx_data *data)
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

int	handle_key_events(int keycode, t_mlx_data *data)
{
	ft_printf("KEY : %d\n", keycode);
	if (keycode == ESC)
		close_window(data);
	if (keycode == ARROW_LEFT)
	{
		data->map.translate_x -= 5;
		translate(data);
	}
	if (keycode == ARROW_RIGHT)
	{
		data->map.translate_x += 5;
		translate(data);
	}
	if (keycode == ARROW_DOWN)
	{
		data->map.translate_y += 5;
		translate(data);
	}
	if (keycode == ARROW_UP)
	{
		data->map.translate_y -= 5;
		translate(data);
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
		zoom(data);
	}
	if (button == ZOOM_IN)
	{
		data->map.zoom += ZOOM_STEP;
		ft_printf("ZOOM IN : %d\n", data->map.zoom);
		zoom(data);
	}
	if (button == Z_DEFAULT)
	{
		data->map.zoom = 1;
		zoom(data);
	}
	if (button == 1)
		ft_printf("clicked (%d, %d)\n", y, x);
	return (EXIT_SUCCESS);
}
