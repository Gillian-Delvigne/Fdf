/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printchar.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/02 09:38:11 by gdelvign          #+#    #+#             */
/*   Updated: 2023/11/20 12:28:53 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/libft.h"

size_t	ft_printchar(va_list lst, size_t *counter)
{
	char		value;

	value = (int)va_arg(lst, int);
	if (!value)
		return (EXIT_FAILURE);
	if (ft_putchar(value, counter))
		return (EXIT_FAILURE);
	return (EXIT_SUCCESS);
}
