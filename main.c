/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/20 10:38:12 by gdelvign          #+#    #+#             */
/*   Updated: 2023/12/18 16:32:49 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/fdf.h"

int	ft_abs(int nb)
{
	if (nb < 0)
		nb *= -1;
	return (nb);
}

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

int	check_coordinates(int x, int y)
{
	if ((x >= 0 && x <= WIN_WIDTH) && (y >= 0 && y <= WIN_HEIGHT))
		return (EXIT_SUCCESS);
	return (EXIT_FAILURE);
}

void	project_isometric(int *pixelX, int *pixelY, int x, int y, int z) 
{
    *pixelX = (x - y) * cos(30 * M_PI / 180);
    *pixelY = (x + y) * sin(30 * M_PI / 180) - z;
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


// Draw the map on the image
int map_to_img(t_mlx_data *data) {
    int y;
    int x;
    int pixelX;
    int pixelY;

    data->map.padding_x = (WIN_WIDTH / data->map.cols) / 2;
    data->map.padding_y = (WIN_HEIGHT / data->map.rows) / 2;
	
    y = 0;
    while(y < data->map.rows) {
        x = 0;
        while (x < data->map.cols) {
            project_isometric(&pixelX, &pixelY, x * data->map.padding_x, y * data->map.padding_y, data->map.mtx[y][x]);
			pixelY += (WIN_HEIGHT / 2) - ((data->map.rows / 2) * data->map.padding_y);
			pixelX += (WIN_WIDTH / 2) - ((data->map.cols / 2) * data->map.padding_x);

            // Draw line to the next pixel in the same row (if within bounds)
            if (x < data->map.cols - 1) {
                int nextPixelX, nextPixelY;
                project_isometric(&nextPixelX, &nextPixelY, (x + 1) * data->map.padding_x, y * data->map.padding_y, data->map.mtx[y][x + 1]);
				nextPixelY += (WIN_HEIGHT / 2) - ((data->map.rows / 2) * data->map.padding_y);
				nextPixelX += (WIN_WIDTH / 2) - ((data->map.cols / 2) * data->map.padding_x);
                draw_line(data, pixelX, pixelY, nextPixelX, nextPixelY, data->map.colors[y][x]);
            }

            // Draw line to the next pixel in the same column (if within bounds)
            if (y < data->map.rows - 1) {
                int nextPixelX, nextPixelY;
                project_isometric(&nextPixelX, &nextPixelY, x * data->map.padding_x, (y + 1) * data->map.padding_y, data->map.mtx[y + 1][x]);
                nextPixelY += (WIN_HEIGHT / 2) - ((data->map.rows / 2) * data->map.padding_y);
				nextPixelX += (WIN_WIDTH / 2) - ((data->map.cols / 2) * data->map.padding_x);
                draw_line(data, pixelX, pixelY, nextPixelX, nextPixelY, data->map.colors[y][x]);
            }
            x++;
        }
        y++;
    }	
    return (EXIT_SUCCESS);
}

int	draw(t_mlx_data *data)
{
	if (!data->win)
		return (EXIT_FAILURE);
	
	// Put map on the image
	map_to_img(data);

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
	size_t 		bytes_read;
	char 		buffer;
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
			line[ft_strlen(line) - 1] = '\0';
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

