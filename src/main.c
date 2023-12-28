/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/20 10:38:12 by gdelvign          #+#    #+#             */
/*   Updated: 2023/12/28 16:38:58 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

int	is_within_window(int x, int y)
{
	if ((x >= 0 && x < WIN_WIDTH) && (y >= 0 && y < WIN_HEIGHT))
		return (true);
	return (false);
}

void	img_pix_put(t_img *img, int x, int y, int color)
{
	char	*pixel;

	if (is_within_window(x, y))
	{
		pixel = img->addr + (y * img->line_len + x * (img->bpp / 8));
		*(int *)pixel = color;
	}
}

void	isometric_projection(t_point *point, float *z_scale)
{
	float	x;
	float	y;
	float	z;
	float	angle;

	x = point->coord[0];
	y = point->coord[1];
	z = point->coord[2] * *(z_scale);
	angle = 0.523599;
	point->iso_coord[0] = (x - y) * cos(angle);
	point->iso_coord[1] = (x + y) * sin(angle) - z;
}

void	center_map(t_point *points, int length, 
	int win_width, int win_height)
{
	float	min[2];
	float	max[2];
	float	center[2];
	int		i;

	min[0] = points[0].iso_coord[0];
	max[0] = points[0].iso_coord[0];
	min[1] = points[0].iso_coord[1];
	max[1] = points[0].iso_coord[1];
	i = -1;
	while (++i < length)
	{
		min[0] = ft_min(min[0], points[i].iso_coord[0]);
		max[0] = ft_max(max[0], points[i].iso_coord[0]);
		min[1] = ft_min(min[1], points[i].iso_coord[1]);
		max[1] = ft_max(max[1], points[i].iso_coord[1]);
	}
	center[0] = (min[0] + max[0]) / 2;
	center[1] = (min[1] + max[1]) / 2;
	i = -1;
	while (++i < length)
	{
		points[i].iso_coord[0]
			= (win_width / 2) - center[0] + points[i].iso_coord[0];
		points[i].iso_coord[1]
			= (win_height / 2) - center[1] + points[i].iso_coord[1];
	}
}

void	scale_map(t_point *points, int length, 
	int win_width, int win_height)
{
	float	max[2];
	float	scale;
	int		i;

	max[0] = 0;
	max[1] = 0;
	i = 0;
	while (i < length)
	{
		max[0] = ft_max(max[0], ft_abs(points[i].iso_coord[X]));
		max[1] = ft_max(max[1], ft_abs(points[i].iso_coord[Y]));
		i++;
	}
	scale = ft_min((win_width - 100) / (2 * max[0]),
			(win_height - 100) / (2 * max[1]));
	i = 0;
	while (i < length)
	{
		points[i].iso_coord[X] *= scale;
		points[i].iso_coord[Y] *= scale;
		i++;
	}
}

int	fill_points(t_map *map)
{
	int	x;
	int	y;
	int	i;

	map->points = ft_calloc((map->cols * map->rows), sizeof(t_point));
	if (!map->points)
		return (0);
	i = 0;
	y = 0;
	while (y < map->rows)
	{
		x = 0;
		while (x < map->cols)
		{
			map->points[i].coord[X] = x;
			map->points[i].coord[Y] = y;
			map->points[i].coord[Z] = map->mtx[y][x];
			map->points[i].hex_color = map->colors[y][x];
			i++;
			x++;
		}
		y++;
	}
	return (1);
}

// Bresenham algorithm to draw lines
int draw_line(t_mlx_data *data, int beginX, int beginY, int endX, int endY, int color)
{
    double	deltaX;
    double	deltaY;
	int 	steps;
	double	xIncrement;
	double	yIncrement;
	double	pixelX;
    double	pixelY;
	int		i;
	
	deltaX = endX - beginX;
	deltaY = endY - beginY;
	if (ft_abs((int)deltaX) > ft_abs((int)deltaY))
		steps = ft_abs((int)deltaX);
	else 
		steps = ft_abs((int)deltaY);
	xIncrement = deltaX / (double)steps;
    yIncrement = deltaY / (double)steps;
	pixelX = beginX;
	pixelY = beginY;
	i = 0;
    while (i <= steps)
    {
        img_pix_put(&(data->img), (int)pixelX, (int)pixelY, color);
        pixelX += xIncrement;
        pixelY += yIncrement;
		i++;
    }
    return (0);
}

void	draw_line_to_right(t_mlx_data *data, t_point *points, int idx)
{
	draw_line(data,
		(int)points[idx].iso_coord[X], (int)points[idx].iso_coord[Y],
		(int)points[idx + 1].iso_coord[X], (int)points[idx + 1].iso_coord[Y],
		points[idx].hex_color);
}

void	draw_line_to_bottom(t_mlx_data *data, t_point *points, int idx, int cols)
{
	draw_line(data, (int)points[idx].iso_coord[X],
		(int)points[idx].iso_coord[Y], (int)points[idx + cols].iso_coord[X],
		(int)points[idx + cols].iso_coord[Y],
		points[idx].hex_color);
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

// Draw the map on the image
int map_to_img(t_mlx_data *data, t_map *map) {

	int i;

	fill_points(map);
	// init map_length
	map->length = map->cols * map->rows;
	i = 0;
	while (i < map->length)
	{
		isometric_projection(&map->points[i], &map->z_scale);
		i++;
	}
	scale_map(map->points, map->length, WIN_WIDTH, WIN_HEIGHT);
	center_map(map->points, map->length, WIN_WIDTH, WIN_HEIGHT);
	draw_map_lines(data, map->points, map->cols, map->rows);
    return (EXIT_SUCCESS);
}

int	draw(t_mlx_data *data)
{
	if (!data->win)
		return (EXIT_FAILURE);
	
	// Put map on the image
	map_to_img(data, &data->map);

	// Put image to window
	mlx_put_image_to_window(data->mlx, data->win, data->img.mlx_img, 0, 0);
	return (EXIT_SUCCESS);
}

int	main(int argc, char const *argv[])
{
	t_mlx_data	data;

	if (argc != 2)
		throw_error(ERR_ARGS);
	fdf_init(&data);
	map_init(argv[1], &data);
	parse_file(argv[1], &data);	
	create_img(&data);
	mlx_hook(data.win, ON_KEYDOWN, 0, handle_key_events, &data);
	mlx_hook(data.win, ON_MOUSEDOWN, 0, handle_mouse_events, &data);
	mlx_hook(data.win, ON_DESTROY, 0, close_window, &data);
	mlx_loop_hook(data.mlx, &draw, &data);				
	mlx_loop(data.mlx);
	return (0);
}
