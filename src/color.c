/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/09 11:27:15 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/13 22:00:12 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

int	get_col_sat(int start, int end, double percentage)
{
	return ((int)((1 - percentage) * start + percentage * end));
}

double	percent(int start, int end, int current)
{
	double	placement;
	double	distance;

	placement = current - start;
	distance = end - start;
	if (distance == 0)
		return (1.0);
	else
		return (placement / distance);
}

int	interpolate_color(int start_color, int end_color, double percentage)
{
	int	red;
	int	green;
	int	blue;

	red = get_col_sat((start_color >> 16) & 0xFF,
			(end_color >> 16) & 0xFF, percentage);
	green = get_col_sat((start_color >> 8) & 0xFF,
			(end_color >> 8) & 0xFF, percentage);
	blue = get_col_sat(start_color & 0xFF, end_color & 0xFF, percentage);
	return ((red << 16) | (green << 8) | blue);
}

void	set_black(t_mlx_data *data)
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
