/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/09 12:49:29 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/09 13:04:23 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

static void	img_pix_put(t_img *img, int x, int y, int color)
{
	char	*pxl;

	if ((x >= 0 && x < WIN_WIDTH) && (y >= 0 && y < WIN_HEIGHT))
	{
		pxl = img->addr + (y * img->line_len + x * (img->bpp / 8));
		*(int *)pxl = color;
	}
}

static void	draw_line(t_mlx_data *data, t_point start, t_point end)
{
	t_pixel	pxl;
	int		steps;
	int		i;

	pxl.x = start.iso_coord[X];
	pxl.y = start.iso_coord[Y];
	pxl.delta_x = end.iso_coord[X] - start.iso_coord[X];
	pxl.delta_y = end.iso_coord[Y] - start.iso_coord[Y];
	if (ft_abs(pxl.delta_x) > ft_abs(pxl.delta_y))
		steps = ft_abs(pxl.delta_x);
	else 
		steps = ft_abs(pxl.delta_y);
	pxl.x_increment = pxl.delta_x / steps;
	pxl.y_increment = pxl.delta_y / steps;
	i = -1;
	while (++i <= steps)
	{
		pxl.percent = percent(start.iso_coord[X], end.iso_coord[X], pxl.x);
		pxl.color = interpolate_color(start.hex_color, 
				end.hex_color, pxl.percent);
		img_pix_put(&(data->img), (int)pxl.x, (int)pxl.y, pxl.color);
		pxl.x += pxl.x_increment;
		pxl.y += pxl.y_increment;
	}
}

static void	draw_line_to_right(t_mlx_data *data, t_point *points, int idx)
{
	draw_line(data, points[idx], points[idx + 1]);
}

static void	draw_line_to_bottom(t_mlx_data *data, t_point *points, 
	int idx, int cols)
{
	draw_line(data, points[idx], points[idx + cols]);
}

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
