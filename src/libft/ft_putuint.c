/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putuint.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/03 14:33:52 by gdelvign          #+#    #+#             */
/*   Updated: 2023/11/20 11:30:17 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/libft.h"

size_t	ft_putuint(unsigned int nb, size_t *counter)
{
	if (nb < 10)
	{
		if (ft_putchar(nb + '0', counter))
			return (EXIT_FAILURE);
	}
	else
	{
		ft_putuint(nb / 10, counter);
		if (ft_putchar(nb % 10 + '0', counter))
			return (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}
