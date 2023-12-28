/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 09:50:44 by gdelvign          #+#    #+#             */
/*   Updated: 2023/12/28 10:09:16 by gdelvign         ###   ########.fr       */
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
