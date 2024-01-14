/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   geometry.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/09 11:35:59 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/14 21:51:05 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

// Apply isometric projection to a unique point
void	isometric_projection(t_point *point, float *z_scale)
{
	float	x;
	float	y;
	float	z;
	float	angle;

	x = point->coord[X];
	y = point->coord[Y];
	z = point->coord[Z] * *(z_scale);
	angle = ISO_RAD;
	point->iso[X] = (x - y) * cos(angle);
	point->iso[Y] = (x + y) * sin(angle) - z;
}

// Center map (all points) in the graphics window
void	center_map(t_map *map, t_point *points, int win_width, int win_height)
{
	t_edges	edges;
	int		i;

	edges.min[X] = points[0].iso[X];
	edges.max[X] = points[0].iso[X];
	edges.min[Y] = points[0].iso[Y];
	edges.max[Y] = points[0].iso[Y];
	i = -1;
	while (++i < map->length)
	{
		edges.min[X] = ft_min(edges.min[X], points[i].iso[X]);
		edges.min[Y] = ft_min(edges.min[Y], points[i].iso[Y]);
		edges.max[X] = ft_max(edges.max[X], points[i].iso[X]);
		edges.max[Y] = ft_max(edges.max[Y], points[i].iso[Y]);
	}
	edges.center[X] = (edges.min[X] + edges.max[X]) / 2;
	edges.center[Y] = (edges.min[Y] + edges.max[Y]) / 2;
	i = -1;
	while (++i < map->length)
	{
		points[i].iso[X] = (win_width / 2) - edges.center[X]
			+ points[i].iso[X] + map->translate_x;
		points[i].iso[Y] = (win_height / 2) - edges.center[Y]
			+ points[i].iso[Y] + map->translate_y;
	}
}

static float	calculate_scale(int win_width, int win_height,
float *max, t_map *map)
{
	float	scale;
	float	margin_width;
	float	margin_height;

	margin_width = win_width * MARGIN;
	margin_height = win_height * MARGIN;
	if (max[X] == 0)
		max[X] = 1.0f;
	if (max[Y] == 0)
		max[Y] = 1.0f;
	scale = ft_min((win_width - 2 * margin_width) / (2 * max[X]),
			(win_height - 2 * margin_height) / (2 * max[Y])) * map->zoom;
	return (scale);
}

// Scale the map to fit the graphic window
void	scale_map(t_map *map, t_point *points, int win_width, int win_height)
{
	float	max[2];
	float	scale;
	int		i;

	max[X] = 0;
	max[Y] = 0;
	i = -1;
	while (++i < map->length)
	{
		max[X] = ft_max(max[X], ft_abs(points[i].iso[X]));
		max[Y] = ft_max(max[Y], ft_abs(points[i].iso[Y]));
	}
	scale = calculate_scale(win_width, win_height, max, map);
	i = -1;
	while (++i < map->length)
	{
		points[i].iso[X] *= scale;
		points[i].iso[Y] *= scale;
	}
}

void	translate(int keycode, t_mlx_data *data)
{
	if (keycode == ARROW_LEFT)
	{
		data->map.translate_x -= TRANS_STEP;
		transform(data);
	}
	if (keycode == ARROW_RIGHT)
	{
		data->map.translate_x += TRANS_STEP;
		transform(data);
	}
	if (keycode == ARROW_DOWN)
	{
		data->map.translate_y += TRANS_STEP;
		transform(data);
	}
	if (keycode == ARROW_UP)
	{
		data->map.translate_y -= TRANS_STEP;
		transform(data);
	}
}
