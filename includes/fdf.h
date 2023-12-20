/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/20 10:38:06 by gdelvign          #+#    #+#             */
/*   Updated: 2023/12/20 12:44:07 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FDF_H
# define FDF_H

# include <math.h>
# include <fcntl.h>
# include <errno.h>
# include <string.h>
# include "libft.h"
# include "../mlx/mlx.h"

enum e_macros
{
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

typedef enum e_bool
{
	false,
	true
}	t_bool;

typedef struct s_point
{
	int	x;
	int	y;
	int	z;
	int	x2;
	int	y2;
	int	z2;
}	t_point;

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
	int		**mtx;
	int		**colors;
	int		rows;
	int		cols;
	double	map_width;
	double	map_height;
	double	padding_x;
	double	padding_y;
	t_point	point;
	t_point	center;
}	t_map;

typedef struct s_mlx_data
{
	void	*mlx;
	void	*win;
	t_map	map;
	t_img	img;
}	t_mlx_data;

int	ft_arr_len(char **arr);
int	ft_is_digit_hex(char c, char *base);
int	ft_atoi_hex(const char *str);
int	ft_abs(int nb);
int	ft_min(int nb1, int nb2);

#endif