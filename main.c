/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/20 10:38:12 by gdelvign          #+#    #+#             */
/*   Updated: 2023/11/20 12:29:25 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/fdf.h"

int	main(int argc, char const *argv[])
{
	if (argc == 2)
	{
		ft_printf("test : %c\n", '#');
		ft_printf("arg : %s\n", argv[1]);
	}
	return (0);
}
