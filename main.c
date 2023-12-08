/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/20 10:38:12 by gdelvign          #+#    #+#             */
/*   Updated: 2023/12/08 16:07:32 by gdelvign         ###   ########.fr       */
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

int	 handle_key_events(int keycode, t_mlx_data *data)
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

int handle_mouse_events(int button, int x, int y, t_mlx_data *data)
{
	// test to silence the unused parameter warning
	printf("%p\n", data->mlx);
	printf("button : %d \n", button);
	printf("x : %d \n", x);
	printf("y : %d \n", y);
	return (EXIT_FAILURE);
}

int close_window(t_mlx_data *data)
{
		mlx_destroy_image(data->mlx, data->img.mlx_img);
		mlx_destroy_window(data->mlx, data->win);
		free(data->mlx);	
		exit(1);
		return (EXIT_SUCCESS);
}

void	img_pix_put(t_img *img, int x, int y, int color)
{
    char    *pixel;

    pixel = img->addr + (y * img->line_len + x * (img->bpp / 8));
    *(int *)pixel = color;
}

// Draw the map on the image (TEST : all pixels will be in the same place : center of the screen for now)
// int	map_to_img(t_mlx_data *data)
// {
// 	int y;
// 	int x;

// 	y = 0;
// 	while(data->map[y])
// 	{
// 		x = 0;
// 		while (data->map[y][x])
// 		{
// 			//printf("%d\n", data->map[y][x]);
// 			img_pix_put(&(data->img), 10, 10, 0xFFFFFF);
// 			x++;
// 		}
// 		y++;
// 	}
// 	return (EXIT_SUCCESS);
// }

int	draw(t_mlx_data *data)
{
	if (!data->win)
		return (EXIT_FAILURE);
	
	//Put map on the image (NOT WORKING)
	//map_to_img(data);
	
		int y;
	int x;

	y = 0;
	while(y < data->map.rows)
	{
		x = 0;
		while (x < data->map.cols)
		{
			//printf("%d\n", data->map[y][x]);
			img_pix_put(&(data->img), x * 20, y * 20, 0xFFFFFF);
			x++;
		}
		y++;
	}

	
	// put one pixel on the image => OK
	//img_pix_put(&(data->img), data->map[5][5], data->map[5][5], 0xFFFFFF);
	//img_pix_put(&(data->img), WIN_WIDTH/2,  WIN_HEIGHT/2, 0xFFFFFF);
		
	// Put image to window
	mlx_put_image_to_window(data->mlx, data->win, data->img.mlx_img, 0, 0);
	return (EXIT_SUCCESS);
}
int	check_coordinates(int x, int y)
{
	if ((x > 0 && x <= WIN_WIDTH) && y > 0 && y <= WIN_HEIGHT)
		return (EXIT_SUCCESS);
	return (EXIT_FAILURE);
}

int	main(int argc, char const *argv[])
{
	t_mlx_data	data;
	int			fd;
	char		*line;
	char		**values;
	int			x;
	int			y;
	size_t 		bytes_read;
	char 		buffer;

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
		bytes_read = 1;
		data.map.rows = 0;
		while (bytes_read != 0)
		{
			bytes_read = read(fd, &buffer, 1);
			if ((int)bytes_read == -1)
				return (0);
			if (buffer == '\n')
				data.map.rows++;
		}
		data.map.rows--;
		close(fd);
		// Memory allocation for the matrix (rows)
		data.map.mtx = (int **)malloc((data.map.rows) * sizeof(int *));
		if (!data.map.mtx)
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
			values = ft_split(line, ' ');
			data.map.cols = ft_arr_len(values) - 1;
		
			data.map.mtx[y] = (int *)malloc(data.map.cols * sizeof(int));
			if (!data.map.mtx[y])
				return (0);
			x = 0;
			while (x < data.map.cols)
			{
				data.map.mtx[y][x] = ft_atoi(values[x]);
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

