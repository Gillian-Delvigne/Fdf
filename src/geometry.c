/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   geometry.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/09 11:35:59 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/10 14:13:16 by gdelvign         ###   ########.fr       */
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

	x = point->coord[0];
	y = point->coord[1];
	z = point->coord[2] * *(z_scale);
	angle = 0.523599;
	point->iso_coord[0] = (x - y) * cos(angle);
	point->iso_coord[1] = (x + y) * sin(angle) - z;
}

// Center map (all points) in the graphics window
void	center_map(t_point *points, int length, int win_width, int win_height)
{
	t_edges	edges;
	int		i;

	edges.min[0] = points[0].iso_coord[0];
	edges.max[0] = points[0].iso_coord[0];
	edges.min[1] = points[0].iso_coord[1];
	edges.max[1] = points[0].iso_coord[1];
	i = -1;
	while (++i < length)
	{
		edges.min[0] = ft_min(edges.min[0], points[i].iso_coord[0]);
		edges.max[0] = ft_max(edges.max[0], points[i].iso_coord[0]);
		edges.min[1] = ft_min(edges.min[1], points[i].iso_coord[1]);
		edges.max[1] = ft_max(edges.max[1], points[i].iso_coord[1]);
	}
	edges.center[0] = (edges.min[0] + edges.max[0]) / 2;
	edges.center[1] = (edges.min[1] + edges.max[1]) / 2;
	i = -1;
	while (++i < length)
	{
		points[i].iso_coord[0]
			= (win_width / 2) - edges.center[0] + points[i].iso_coord[0];
		points[i].iso_coord[1]
			= (win_height / 2) - edges.center[1] + points[i].iso_coord[1];
	}
}

// Scale the map to fit the graphic window
void	scale_map(t_map *map, t_point *points, int win_width, int win_height)
{
	float	max[2];
	float	scale;
	float	margin_width;
	float	margin_height;
	int		i;

	margin_width = win_width * MARGIN;
	margin_height = win_height * MARGIN;
	max[0] = 0;
	max[1] = 0;
	i = -1;
	while (++i < map->length)
	{
		max[0] = ft_max(max[0], ft_abs(points[i].iso_coord[X]));
		max[1] = ft_max(max[1], ft_abs(points[i].iso_coord[Y]));
	}
	scale = ft_min((win_width - 2 * margin_width) / (2 * max[0]),
			(win_height - 2 * margin_height) / (2 * max[1])) * map->zoom;
	i = -1;
	while (++i < map->length)
	{
		points[i].iso_coord[X] *= scale;
		points[i].iso_coord[Y] *= scale;
	}
}
