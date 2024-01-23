/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/09 12:49:29 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/23 10:00:59 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

/* Places a pixel on the image at the specified coordinates 
with the given color */
void	img_pix_put(t_img *img, int x, int y, int color)
{
	char	*pxl;

	if ((x >= 0 && x < WIN_WIDTH) && (y >= 0 && y < WIN_HEIGHT))
	{
		pxl = img->addr + (y * img->line_len + x * (img->bpp / 8));
		*(int *)pxl = color;
	}
}

/* Draws a line between two points on the image using Bresenham's algorithm */
static void	draw_line(t_mlx_data *data, t_point start, t_point end)
{
	t_pixel	pxl;
	int		steps;
	int		i;

	pxl.x = start.iso[X];
	pxl.y = start.iso[Y];
	pxl.delta_x = end.iso[X] - start.iso[X];
	pxl.delta_y = end.iso[Y] - start.iso[Y];
	if (ft_abs(pxl.delta_x) > ft_abs(pxl.delta_y))
		steps = ft_abs(pxl.delta_x);
	else
		steps = ft_abs(pxl.delta_y);
	pxl.x_increment = pxl.delta_x / steps;
	pxl.y_increment = pxl.delta_y / steps;
	i = -1;
	while (++i <= steps)
	{
		pxl.percent = percent(start.iso[X], end.iso[X], pxl.x);
		pxl.color = interpolate_color(start.hex_color,
				end.hex_color, pxl.percent);
		img_pix_put(&(data->img), (int)pxl.x, (int)pxl.y, pxl.color);
		pxl.x += pxl.x_increment;
		pxl.y += pxl.y_increment;
	}
}

/* Draws a horizontal line from a point to the point directly to its right */
static void	draw_line_to_right(t_mlx_data *data, t_point *points, int idx)
{
	draw_line(data, points[idx], points[idx + 1]);
}

/* Draws a vertical line from a point to the point directly below it */
static void	draw_line_to_bottom(t_mlx_data *data, t_point *points,
	int idx, int cols)
{
	draw_line(data, points[idx], points[idx + cols]);
}

/* Iterates over all points in the map to draw lines between them */
void	draw_map_lines(t_mlx_data *data, t_point *points, int cols, int rows)
{
	int	x;
	int	y;
	int	idx;

	y = -1;
	while (++y < rows)
	{
		x = -1;
		while (++x < cols)
		{
			idx = y * cols + x;
			if (x < cols - 1)
				draw_line_to_right(data, points, idx);
			if (y < rows - 1)
				draw_line_to_bottom(data, points, idx, cols);
		}
	}
}
