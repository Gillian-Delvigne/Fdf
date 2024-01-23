/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   geometry2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/11 11:56:23 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/23 09:53:56 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

/* Applies rotation around the X-axis to a point based on a given angle */
void	rotate_x(t_point *point, double theta, t_edges *edges)
{
	double	y_new;
	double	z_new;

	point->iso[Y] -= edges->center[Y];
	point->iso[Z] -= edges->center[Z];
	y_new = point->iso[Y] * cos(theta) - point->iso[Z] * sin(theta);
	z_new = point->iso[Y] * sin(theta) + point->iso[Z] * cos(theta);
	point->iso[Y] = y_new + edges->center[Y];
	point->iso[Z] = z_new + edges->center[Z];
}

/* Applies rotation around the Y-axis to a point based on a given angle */
void	rotate_y(t_point *point, double theta, t_edges *edges)
{
	double	x_new;
	double	z_new;

	point->iso[X] -= edges->center[X];
	point->iso[Z] -= edges->center[Z];
	x_new = point->iso[X] * cos(theta) - point->iso[Z] * sin(theta);
	z_new = point->iso[Z] * cos(theta) + point->iso[X] * sin(theta);
	point->iso[X] = x_new + edges->center[X];
	point->iso[Z] = z_new + edges->center[Z];
}

/* Applies rotations to all points in the map along the X and Y axes */
void	rotate(t_map *map)
{
	t_edges	edges;
	int		i;

	edges = calculate_edges(map->points, map->length);
	i = -1;
	while (++i < map->length)
	{
		rotate_x(&map->points[i], map->theta_x, &edges);
		rotate_y(&map->points[i], map->theta_y, &edges);
	}
}

/* Translates the map based on arrow key inputs for movement */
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
