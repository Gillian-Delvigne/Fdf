/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/20 10:38:06 by gdelvign          #+#    #+#             */
/*   Updated: 2023/12/28 12:40:05 by gdelvign         ###   ########.fr       */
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

# define TITLE "Fdf by Gillian"
# define ERR_ARGS "❌ Incorrect number of arguments, 1 is expected"
# define ERR_MLX "❌ MLX initialization error. Please try again"
# define ERR_WIN "❌ Unable to open graphic window. Please try again"
# define ERR_OPEN "❌ Error opening the file"
# define ERR_READ "❌ Error reading the file"
# define ERR_MEM "❌ Something went wrong with memory allocation"

enum e_macros
{
	WIN_WIDTH = 1200,
	WIN_HEIGHT = 620,
	X = 0,
	Y = 1,
	Z = 2,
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
	float	coord[3];
	float	iso_coord[3];
	int		color;
	int		hex_color;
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
	int		length;
	float	z_scale;
	t_point	*points;
	double	map_width;
	double	map_height;
	double	padding_x;
	double	padding_y;
}	t_map;

typedef struct s_mlx_data
{
	void	*mlx;
	void	*win;
	t_map	map;
	t_img	img;
}	t_mlx_data;

int		ft_arr_len(char **arr);
int		ft_is_digit_hex(char c, char *base);
int		ft_atoi_hex(const char *str);
int		ft_abs(int nb);
double	ft_min(double nb1, double nb2);
double	ft_max(double nb1, double nb2);
void	throw_error(char *s);
void	fdf_init(t_mlx_data	*data);
void	map_init(const char *file, t_mlx_data *data);

#endif