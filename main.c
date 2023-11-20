/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/20 10:38:12 by gdelvign          #+#    #+#             */
/*   Updated: 2023/11/20 16:35:19 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/fdf.h"

int	main(int argc, char const *argv[])
{
	void	*mlx;
	void	*mlx_win;

	if (argc == 2)
	{
		mlx = mlx_init();
		mlx_win = mlx_new_window(mlx, 1200, 680, "Hello world!");
		ft_printf("arg : %s\n", argv[1]);
		ft_printf("mlx_win_id : %i\n", &mlx_win);
		mlx_loop(mlx);

	}
	return (0);
}

