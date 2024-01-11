/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   geometry2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/11 11:56:23 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/11 11:57:09 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

void	rotate_x(t_point *point, double theta)
{
	double	y_new;
	double	z_new;

	y_new = point->iso[Y] * cos(theta) - point->iso[Z] * sin(theta);
	z_new = point->iso[Y] * sin(theta) + point->iso[Z] * cos(theta);
	point->iso[Y] = y_new;
	point->iso[Z] = z_new;
}

void	rotate_y(t_point *point, double theta)
{
	double	x_new;
	double	z_new;

	x_new = point->iso[X] * cos(theta) - point->iso[Z] * sin(theta);
	z_new = point->iso[Z] * cos(theta) + point->iso[X] * sin(theta);
	point->iso[X] = x_new;
	point->iso[Z] = z_new;
}

void	rotate_z(t_point *point, double theta)
{
	double	x_new;
	double	y_new;

	x_new = point->iso[X] * cos(theta) - point->iso[Y] * sin(theta);
	y_new = point->iso[X] * sin(theta) + point->iso[Y] * cos(theta);
	point->iso[X] = x_new;
	point->iso[Y] = y_new;
}

void	rotate(t_map *map)
{
	int	i;

	i = -1;
	while (++i < map->length)
	{
		rotate_x(&map->points[i], map->theta_x);
		rotate_y(&map->points[i], map->theta_y);
		rotate_z(&map->points[i], map->theta_z);
	}
}
