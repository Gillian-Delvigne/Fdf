/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/20 10:38:06 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/19 12:11:46 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FDF_H
# define FDF_H

# include <math.h>
# include <fcntl.h>
# include <errno.h>
# include <string.h>
# include "../libft/libft.h"
# include "../mlx/mlx.h"

// Title of the graphic window
# define TITLE "Fdf by Gillian"

// Error messages format
# define ERR_ARGS "❌\033[0;31m Incorrect number of arguments, 1 is expected."
# define ERR_MLX "❌\033[0;31m MLX initialization error. Please try again."
# define ERR_WIN "❌\033[0;31m Unable to open graphic window. Please try again."
# define ERR_OPEN "❌\033[0;31m Error opening the file. Check that it exists \
and that you have rights to open it."
# define ERR_READ "❌\033[0;31m Error reading the file."
# define ERR_MEM "❌\033[0;31m Something went wrong with memory allocation."
# define ERR_MAP "❌\033[0;31m Fdf map file seems to be empty."

// MACROS
// margin of 1% minimum for map scaling
# define MARGIN 0.01f
// 30° in radians for isometric projection
# define ISO_RAD 0.523599
// 5° in radians for map rotations
# define ROT_RAD 0.0872665

enum e_fdf_macros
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
	ESC = 53,
	ARROW_LEFT = 123,
	ARROW_RIGHT = 124,
	ARROW_DOWN = 125,
	ARROW_UP = 126,
	C_DEFAULT = 0x00C471ED,
	C_UP = 0x00F64F59,
	C_DOWN = 0x0012C2E9,
	ZOOM_IN = 4,
	ZOOM_OUT = 5,
	ZOOM_STEP = 1,
	Z_DEFAULT = 3,
	TRANS_STEP = 10,
	ROT_X_F = 7,
	ROT_X_B = 1,
	ROT_Y_F = 16,
	ROT_Y_B = 4,
	ALL_DEFAULT = 2
};

typedef enum e_bool
{
	false = 0,
	true = 1
}	t_bool;

typedef struct s_point
{
	float	coord[3];
	float	iso[3];
	int		hex_color;
}	t_point;

typedef struct s_pixel
{
	double	x;
	double	y;
	double	delta_x;
	double	delta_y;
	double	x_increment;
	double	y_increment;
	double	percent;
	int		color;
}	t_pixel;

typedef struct s_edges
{
	float	min[3];
	float	max[3];
	float	center[3];
}	t_edges;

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
	int		zoom;
	int		translate_x;
	int		translate_y;
	double	theta_x;
	double	theta_y;
}	t_map;

typedef struct s_mlx_data
{
	void	*mlx;
	void	*win;
	t_map	map;
	t_img	img;
}	t_mlx_data;

// Functions in main.c
int		draw(t_mlx_data *data);

// Functions in fdf_init.c
void	fdf_init(t_mlx_data	*data);

// Functions in parse_file.c
int		parse_file(const char *file, t_mlx_data *data);

// Functions in create_img.c
void	create_img(t_mlx_data *data);

// Functions in draw.c
void	img_pix_put(t_img *img, int x, int y, int color);
void	draw_map_lines(t_mlx_data *data, t_point *points, int cols, int rows);

// Functions in color.c
int		get_col_sat(int start, int end, double percentage);
double	percent(int start, int end, int current);
int		interpolate_color(int start_color, int end_color, double percentage);
void	set_black(t_mlx_data *data);

// Functions in geometry.c
void	isometric_projection(t_point *point, float *z_scale);
t_edges	calculate_edges(t_point *points, int length);
void	center_map(t_map *map, t_point *points, int win_width, int win_height);
void	scale_map(t_map *map, t_point *points, int win_width, int win_height);

// Functions in geometry2.c
void	rotate_x(t_point *point, double theta, t_edges *edges);
void	rotate_y(t_point *point, double theta, t_edges *edges);
void	rotate(t_map *map);
void	translate(int keycode, t_mlx_data *data);

// Functions in error.c
void	free_map(t_map *map);
void	throw_error(char *s, t_mlx_data *data);
void	throw_error_parsing(char *s, t_mlx_data *data,
			char	**values, char	*line);

// Functions in map_init.c	
void	map_params(t_mlx_data *data);
void	map_init(const char *file, t_mlx_data *data);

// Functions in handle_events.c
int		transform(t_mlx_data *data);
int		close_window(t_mlx_data *data);
int		handle_key_events(int keycode, t_mlx_data *data);
int		handle_mouse_events(int button, int x, int y, t_mlx_data *data);

// Functions in utils.c
int		ft_arr_len(char **arr);
int		ft_is_digit_hex(char c, char *base);
int		ft_atoi_hex(const char *str);
int		ft_abs(int nb);
t_bool	is_valid_key(int keycode);

// Functions in utils2.c
double	ft_min(double nb1, double nb2);
double	ft_max(double nb1, double nb2);
void	free_2d_array(int **arr, int size);
void	*free_values(char **values);

#endif