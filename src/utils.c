/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/27 10:15:12 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/23 09:38:03 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include "../includes/fdf.h"

/* Counts the number of strings in a null-terminated array of strings */
int	ft_arr_len(char **arr)
{
	int	y;

	y = 0;
	if (arr)
	{
		while (arr[y] != NULL)
			y++;
	}
	return (y);
}

/* Checks if a character is a hexadecimal digit based on a given base string */
int	ft_is_digit_hex(char c, char *base)
{
	size_t	i;

	i = 0;
	while (i < ft_strlen(base))
	{
		if (ft_toupper(c) == base[i])
			return (i);
		i++;
	}
	return (-1);
}

/* Converts a string representing a hexadecimal number to an integer */
int	ft_atoi_hex(const char *str)
{
	int				i;
	unsigned long	nb;

	nb = 0;
	i = 0;
	if (!str)
		return (EXIT_FAILURE);
	if (str[i] == '0' && str[i + 1] == 'x')
	{
		i += 2;
		while (ft_is_digit_hex(str[i], HEX_BASE_UP) >= 0)
			nb = (nb * 16) + ft_is_digit_hex(str[i++], HEX_BASE_UP);
	}
	return ((int)nb);
}

/* Returns the absolute value of an integer */
int	ft_abs(int nb)
{
	if (nb < 0)
		nb *= -1;
	return (nb);
}

/* Determines if a keycode corresponds to a valid key for rotation functions */
t_bool	is_valid_key(int keycode)
{
	if (keycode == ROT_X_F
		|| keycode == ROT_X_B
		|| keycode == ROT_Y_F
		|| keycode == ROT_Y_B)
		return (true);
	return (false);
}
