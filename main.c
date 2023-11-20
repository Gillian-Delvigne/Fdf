/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/20 10:38:12 by gdelvign          #+#    #+#             */
/*   Updated: 2023/11/20 15:00:50 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/fdf.h"

int	main(int argc, char const *argv[])
{
	void	*mlx;
	//void	*mlx_win;

	if (argc == 2)
	{
		ft_printf("test : %c\n", '#');
		ft_printf("arg : %s\n", argv[1]);
		
		mlx = mlx_init();
		mlx_new_window(mlx, 600, 338, "Hello world!");
		mlx_loop(mlx);

	}
	return (0);
}

