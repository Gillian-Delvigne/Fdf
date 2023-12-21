/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/20 10:38:12 by gdelvign          #+#    #+#             */
/*   Updated: 2023/12/21 20:26:02 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/fdf.h"

static void	*free_values(char **values)
{
	int	i;

	i = 0;
	while (values[i])
		free(values[i++]);
	free(values);
	return (NULL);
}

int	handle_key_events(int keycode, t_mlx_data *data)
{
	if (keycode == ESC)
	{
		mlx_destroy_image(data->mlx, data->img.mlx_img);
		mlx_destroy_window(data->mlx, data->win);
		free(data->mlx);
		exit(1);
		return (EXIT_SUCCESS);
	}
	return (EXIT_FAILURE);
}

int	handle_mouse_events(int button, int x, int y, t_mlx_data *data)
{
	// test to silence the unused parameter warning
	printf("%p\n", data->mlx);
	printf("button : %d \n", button);
	printf("x : %d \n", x);
	printf("y : %d \n", y);
	return (EXIT_FAILURE);
}

int	close_window(t_mlx_data *data)
{
	mlx_destroy_image(data->mlx, data->img.mlx_img);
	mlx_destroy_window(data->mlx, data->win);
	free(data->mlx);
	exit(1);
	return (EXIT_SUCCESS);
}

void	img_pix_put(t_img *img, int x, int y, int color)
{
	char	*pixel;

	pixel = img->addr + (y * img->line_len + x * (img->bpp / 8));
	*(int *)pixel = color;
}

int	check_coordinates(int x, int y)
{
	if ((x >= 0 && x <= WIN_WIDTH) && (y >= 0 && y <= WIN_HEIGHT))
		return (EXIT_SUCCESS);
	return (EXIT_FAILURE);
}

void	isometric_projection(t_point *point)
{
	float	x;
	float	y;
	float	z;
	float	angle;

	x = point->coord[0];
	y = point->coord[1];
	z = point->coord[2];
	angle = 0.523599; // 30° en radians
	point->iso_coord[0] = (x - y) * cos(angle);
	point->iso_coord[1] = -z + (x + y) * sin(angle);
}

void	center_map(t_point *points, int total_points, 
	int win_width, int win_height)
{
	float	min[2];
	float	max[2];
	float	center[2];
	int		i;

	min[0] = points[0].iso_coord[0];
	max[0] = points[0].iso_coord[0];
	min[1] = points[0].iso_coord[1];
	max[1] = points[0].iso_coord[1];
	i = -1;
	while (++i < total_points)
	{
		min[0] = fmin(min[0], points[i].iso_coord[0]);
		max[0] = fmax(max[0], points[i].iso_coord[0]);
		min[1] = fmin(min[1], points[i].iso_coord[1]);
		max[1] = fmax(max[1], points[i].iso_coord[1]);
	}
	center[0] = (min[0] + max[0]) / 2;
	center[1] = (min[1] + max[1]) / 2;
	i = -1;
	while (++i < total_points)
	{
		points[i].iso_coord[0]
			= (win_width / 2) - center[0] + points[i].iso_coord[0];
		points[i].iso_coord[1]
			= (win_height / 2) - center[1] + points[i].iso_coord[1];
	}
}

void	scale_map(t_point *points, int total_points, 
	int win_width, int win_height)
{
	float	max[2];
	float	scale;
	int		i;

	max[0] = 0;
	max[1] = 0;
	i = -1;
	while (++i < total_points)
	{
		max[0] = fmax(max[0], fabs(points[i].iso_coord[X]));
		max[1] = fmax(max[1], fabs(points[i].iso_coord[Y]));
	}
	scale = fmin((win_width - 100) / (2 * max[0]),
			(win_height - 100) / (2 * max[1]));
	i = -1;
	while (++i < total_points)
	{
		points[i].iso_coord[X] *= scale;
		points[i].iso_coord[Y] *= scale;
	}
}

void	fill_points(t_map *map)
{
	int	x;
	int	y;
	int	i;

	map->points = ft_calloc((map->cols * map->rows), sizeof(t_point));
	i = 0;
	y = 0;
	while (y < map->rows)
	{
		x = 0;
		while (x < map->cols)
		{
			map->points[i].coord[X] = x;
			map->points[i].coord[Y] = y;
			map->points[i].coord[Z] = map->mtx[y][x];
			map->points[i].hex_color = map->colors[y][x];
			i++;
			x++;
		}
		y++;
	}
}

// Bresenham algorithm to draw lines
int draw_line(t_mlx_data *data, int beginX, int beginY, int endX, int endY, int color)
{
    double	deltaX;
    double	deltaY;
	int 	steps;
	double	xIncrement;
	double	yIncrement;
	double	pixelX;
    double	pixelY;
	int		i;
	
	deltaX = endX - beginX;
	deltaY = endY - beginY;
	if (ft_abs((int)deltaX) > ft_abs((int)deltaY))
		steps = ft_abs((int)deltaX);
	else 
		steps = ft_abs((int)deltaY);
	xIncrement = deltaX / (double)steps;
    yIncrement = deltaY / (double)steps;
	pixelX = beginX;
	pixelY = beginY;
	i = 0;
    while (i <= steps)
    {
        img_pix_put(&(data->img), (int)pixelX, (int)pixelY, color);
        pixelX += xIncrement;
        pixelY += yIncrement;
		i++;
    }
    return (0);
}

void	draw_line_to_right(t_mlx_data *data, t_point *points, int idx, int cols)
{
	draw_line(data,
		(int)points[idx].iso_coord[X], (int)points[idx].iso_coord[Y],
		(int)points[idx + 1].iso_coord[X], (int)points[idx + 1].iso_coord[Y],
		points[idx].hex_color);
}

void	draw_line_to_bottom(t_mlx_data *data, t_point *points, int idx, int cols)
{
	draw_line(data, (int)points[idx].iso_coord[X],
		(int)points[idx].iso_coord[Y], (int)points[idx + cols].iso_coord[X],
		(int)points[idx + cols].iso_coord[Y],
		points[idx].hex_color);
}

void	draw_map_lines(t_mlx_data *data, t_point *points, int cols, int rows)
{
	int	x;
	int	y;
	int	idx;

	y = -1;
	while (++y < rows)
	{
		x = -1;
		while (++x < cols)
		{
			idx = y * cols + x;
			if (x < cols - 1)
				draw_line_to_right(data, points, idx, cols);
			if (y < rows - 1)
				draw_line_to_bottom(data, points, idx, cols);
		}
	}
}

// Draw the map on the image
int map_to_img(t_mlx_data *data, t_map *map) {

	int i;

	fill_points(map);
	map->total_points = map->cols * map->rows;
	i = 0;
	while (i < map->total_points)
	{
		isometric_projection(&map->points[i]);
		i++;
	}
	center_map(map->points, map->total_points, WIN_WIDTH, WIN_HEIGHT);
	scale_map(map->points, map->total_points, WIN_WIDTH, WIN_HEIGHT);
	draw_map_lines(data, map->points, map->cols, map->rows);
    return (EXIT_SUCCESS);
}

int	draw(t_mlx_data *data)
{
	if (!data->win)
		return (EXIT_FAILURE);
	
	// Put map on the image
	map_to_img(data, &data->map);

	// Put image to window
	mlx_put_image_to_window(data->mlx, data->win, data->img.mlx_img, 0, 0);
	return (EXIT_SUCCESS);
}

int	main(int argc, char const *argv[])
{
	t_mlx_data	data;
	int			fd;
	char		*line;
	char		**values;
	int			x;
	int			y;
	char		**temp;

	// If argument number is ok
	if (argc == 2)
	{
		// Initialize the connection to X server 
		data.mlx = mlx_init();
		if (data.mlx == NULL)
			return (EXIT_FAILURE);			
	
		// Initialize a new window on screen
		data.win = mlx_new_window(data.mlx, WIN_WIDTH, WIN_HEIGHT, "Fdf by Gillian");
		if (data.win == NULL)
			return (EXIT_FAILURE);
			
		// Handle and parse the .fdf file to know number of rows (in the map/matrix)
		fd = open(argv[1], O_RDONLY);
		if (fd == -1)
			return (ft_printf("%s", strerror(errno)));
		data.map.rows = 0;
		while (1)
		{
			line = get_next_line(fd);
			if (line == NULL)
			{
				free(line);
				break ;
			}
			if (line != NULL && line[0] != '\n')
			{
				data.map.rows++;
				free(line);
			}
		}
		close(fd);
		
		// Memory allocation for the matrix (rows)
		data.map.mtx = (int **)malloc((data.map.rows) * sizeof(int *));
		data.map.colors = (int **)malloc((data.map.rows) * sizeof(char *));
		if (!data.map.mtx || !data.map.colors)
			return (0);
		
		// Parse file to extract each value and convert it to integer
		y = 0;
		fd = open(argv[1], O_RDONLY);
		if (fd == -1)
			return (ft_printf("%s", strerror(errno)));	
		while (1)
		{
			line = get_next_line(fd);
			if (line == NULL)
			{
				free(line);
				break ;
			}
			if (ft_strlen(line) == '\n')
				line[ft_strlen(line) - 1] = '\0';
			else 
				line[ft_strlen(line)] = '\0';
			values = ft_split(line, ' ');
			data.map.cols = ft_arr_len(values);
			data.map.mtx[y] = (int *)malloc(data.map.cols * sizeof(int));
			data.map.colors[y] = (int *)malloc(data.map.cols * sizeof(int));
			if (!data.map.mtx[y] || !data.map.colors[y])
				return (0);
			x = 0;
			while (x < data.map.cols)
			{
				if (ft_strchr(values[x], ','))
				{
					temp = ft_split(values[x], ',');
					data.map.mtx[y][x] = ft_atoi(temp[0]);
					data.map.colors[y][x] = ft_atoi_hex(temp[1]);
					free_values(temp);
				}
				else
				{ 
					data.map.mtx[y][x] = ft_atoi(values[x]);
					data.map.colors[y][x] = ft_atoi_hex("0xFFFFFF");
				}
				x++;
			}
			y++;
		}
		free(line);
		free_values(values);
	
		// Create a new image
		data.img.mlx_img = mlx_new_image(data.mlx, WIN_WIDTH, WIN_HEIGHT);
		// Get image useful params 
		data.img.addr = mlx_get_data_addr(data.img.mlx_img, &data.img.bpp,
			&data.img.line_len, &data.img.endian);
			
		// Handle events
		mlx_hook(data.win, ON_KEYDOWN, 0, handle_key_events, &data);
		mlx_hook(data.win, ON_MOUSEDOWN, 0, handle_mouse_events, &data);
		mlx_hook(data.win, ON_DESTROY, 0, close_window, &data);

		// Lauch the draw (render) function before loop
		mlx_loop_hook(data.mlx, &draw, &data);
					
		// Infinite loop to keep the window alive and handle events
		mlx_loop(data.mlx);
		mlx_destroy_window(data.mlx, data.win);
		free(data.mlx);
		close(fd);
	}
	return (0);
}

