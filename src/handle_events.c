/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_events.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 15:22:16 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/09 13:05:10 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

int	close_window(t_mlx_data *data)
{
	mlx_destroy_image(data->mlx, data->img.mlx_img);
	mlx_destroy_window(data->mlx, data->win);
	free_map(&data->map);
	free(data->mlx);
	exit(1);
}

int	handle_key_events(int keycode, t_mlx_data *data)
{
	if (keycode == ESC)
		close_window(data);
	return (0);
}

int	handle_mouse_events(int button, int x, int y, t_mlx_data *data)
{
	// test to silence the unused parameter warning
	printf("%p\n", data->mlx);
	printf("button : %d \n", button);
	printf("x : %d \n", x);
	printf("y : %d \n", y);
	return (EXIT_FAILURE);
}
