/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 09:50:44 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/23 09:49:37 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

/* Returns the smaller of two double values */
double	ft_min(double nb1, double nb2)
{
	if (nb1 < nb2)
		return (nb1);
	else
		return (nb2);
}

/* Returns the larger of two double values */
double	ft_max(double nb1, double nb2)
{
	if (nb1 > nb2)
		return (nb1);
	else
		return (nb2);
}

/* Frees a 2-dimensional integer array and sets its pointers to NULL */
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

/* Frees an array of strings and sets its pointer to NULL */
void	*free_values(char **values)
{
	int	i;

	i = 0;
	while (values[i])
		free(values[i++]);
	free(values);
	return (NULL);
}
