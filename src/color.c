/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/09 11:27:15 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/23 10:05:05 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

/* Calculates the color saturation based on the start 
and end colors and percentage */
int	get_col_sat(int start, int end, double percentage)
{
	return ((int)((1 - percentage) * start + percentage * end));
}

/* Calculates the percentage of the current position 
between start and end points */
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

/* Interpolates between two colors based on a percentage.
Breaks down the colors into RGB components 
and interpolates each component */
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

/* Sets the entire image to black by iterating over each pixel */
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
