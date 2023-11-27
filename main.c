/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/20 10:38:12 by gdelvign          #+#    #+#             */
/*   Updated: 2023/11/27 16:28:12 by gdelvign         ###   ########.fr       */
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
		// mlx_destroy_image(data->mlx);
		mlx_destroy_window(data->mlx, data->win);
		free(data->mlx);	
		exit(1);
		return (EXIT_SUCCESS);
	}
	return (EXIT_FAILURE);
}

int handle_mouse_events(int button, int x, int y, t_mlx_data *data)
{
	printf("button : %d \n", button);
	printf("x : %d \n", x);
	printf("y : %d \n", y);
	printf("%p \n", data->mlx);
	printf("%p \n", data->win);
	return (EXIT_FAILURE);
}

int close_window(t_mlx_data *data)
{
		// mlx_destroy_image(data->mlx);
		mlx_destroy_window(data->mlx, data->win);
		free(data->mlx);	
		exit(1);
		return (EXIT_SUCCESS);
}

int	main(int argc, char const *argv[])
{
	t_mlx_data	data;
	int			fd;
	char		*line;
	char		**values;
	int			**map;
	//int			x;
	int			y;
	int			z;
	int			cols;
	size_t 		bytes_read;
	char 		buffer;
	int 		rows;

	//x = 0;
	// If argument number is ok
	if (argc == 2)
	{
		// Initialize the connection to X server 
		data.mlx = mlx_init();
		if (data.mlx == NULL)
			return (EXIT_FAILURE);			
	
		// Initialize a new window on screen
		data.win = mlx_new_window(data.mlx, WIDTH, HEIGHT, "Fdf by Gillian");
		if (data.win == NULL)
			return (EXIT_FAILURE);
			
		// Handle and parse the .fdf file
		fd = open(argv[1], O_RDONLY);
		if (fd == -1)
			return (ft_printf("%s", strerror(errno)));
		bytes_read = 1;
		rows = 0;
		while (bytes_read != 0)
		{
			bytes_read = read(fd, &buffer, 1);
			if ((int)bytes_read == -1)
				return (0);
			if (buffer == '\n')
				rows++;
		}
		close(fd);
		map = (int **)malloc((rows - 1) * sizeof(int *));
		if (!map)
			return (0);
		
		// Parse file, extract each value and convert it to integer
		z = 0;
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
			cols = ft_arr_len(values);
			map[z] = (int *)malloc(cols * sizeof(int));
			if (!map[z])
				return (0);
			y = 0;
			while (values[y])
			{
				map[z][y] = ft_atoi(values[y]);
				y++;	
			}
			z++;
		}
		free(line);
		free_values(values);
		
		
		// Handle events
		mlx_hook(data.win, ON_KEYDOWN, 0, handle_key_events, &data);
		mlx_hook(data.win, ON_MOUSEDOWN, 0, handle_mouse_events, &data);
		mlx_hook(data.win, ON_DESTROY, 0, close_window, &data);
		
		// mlx_pixel_put(data.mlx, data.win, x, y, 0xFFFFFF);
					
		// Infinite loop to keep the window alive and handle events
		mlx_loop(data.mlx);
		mlx_destroy_window(data.mlx, data.win);
		free(data.mlx);
		close(fd);
	}
	return (0);
}

