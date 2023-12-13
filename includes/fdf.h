/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/20 10:38:06 by gdelvign          #+#    #+#             */
/*   Updated: 2023/12/13 17:09:47 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FDF_H
# define FDF_H

# include <math.h>
# include <fcntl.h>
# include <errno.h>
# include <string.h>
# include "../mlx_home/mlx.h"
# include "libft.h"

enum e_macros {
	WIN_WIDTH = 1200,
	WIN_HEIGHT = 620,
	ON_KEYDOWN = 2,
	ON_KEYUP = 3,
	ON_MOUSEDOWN = 4,
	ON_MOUSEUP = 5,
	ON_MOUSEMOVE = 6,
	ON_EXPOSE = 12,
	ON_DESTROY = 17,
	ESC = 53
};

typedef struct s_img
{
	void	*mlx_img;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
}	t_img;

typedef struct s_map
{
	int	**mtx;
	int	**colors;
	int	rows;
	int	cols;
}	t_map;

typedef struct s_mlx_data
{
	void	*mlx;
	void	*win;
	t_map	map;
	t_img	img;
}	t_mlx_data;

int	ft_arr_len(char **arr);

#endif