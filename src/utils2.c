/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 09:50:44 by gdelvign          #+#    #+#             */
/*   Updated: 2023/12/28 15:33:31 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

double	ft_min(double nb1, double nb2)
{
	if (nb1 < nb2)
		return (nb1);
	else 
		return (nb2);
}

double	ft_max(double nb1, double nb2)
{
	if (nb1 > nb2)
		return (nb1);
	else 
		return (nb2);
}

void	free_2d_array(int **arr, int size)
{
	int	i;

	if (arr)
	{
		i = -1;
		while (++i < size)
		{
			free(arr[i]);
			arr[i] = NULL;
		}
		free(arr);
		arr = NULL;
	}
}

void	free_map(t_map *map)
{
	if (!map)
		return ;
	free_2d_array(map->mtx, map->rows);
	free_2d_array(map->colors, map->rows);
	free(map->points);
	map->points = NULL;
}

void	*free_values(char **values)
{
	int	i;

	i = 0;
	while (values[i])
		free(values[i++]);
	free(values);
	return (NULL);
}
