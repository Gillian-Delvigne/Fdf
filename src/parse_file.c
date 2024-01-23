/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_file.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/28 13:45:23 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/23 09:48:10 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

/* Opens a file for reading and handles errors 
if the file cannot be opened */
static int	open_file(const char *file, t_mlx_data *data)
{
	int	fd;

	fd = open(file, O_RDONLY);
	if (fd == -1)
		throw_error(ERR_OPEN, data);
	return (fd);
}

/* Trims trailing spaces or newline characters from a string */
static void	trim_line(char *line)
{
	size_t	len;

	if (!line)
		return ;
	len = ft_strlen(line);
	while (!ft_isdigit(line[len]))
		len--;
	line[len + 1] = '\0';
}

/* Assigns a color based on the Z value of a point */
static void	define_color(int *color, int z_value)
{
	if (z_value == 0)
		*(color) = C_DEFAULT;
	else if (z_value > 0)
		*(color) = C_UP;
	else
		*(color) = C_DOWN;
}

/* Populates a single row of the map matrix with values from the file */
static void	fill_matrix(int row, t_mlx_data *data, char **values)
{
	int		col;
	char	**temp;

	col = 0;
	while (col < data->map.cols)
	{
		if (ft_strchr(values[col], ','))
		{
			temp = ft_split(values[col], ',');
			data->map.mtx[row][col] = ft_atoi(temp[0]);
			data->map.colors[row][col] = ft_atoi_hex(temp[1]);
			free_values(temp);
		}
		else
		{
			data->map.mtx[row][col] = ft_atoi(values[col]);
			define_color(&data->map.colors[row][col], data->map.mtx[row][col]);
		}
		col++;
	}
}

/* Reads the FDF file and populates the map's matrix and colors arrays */
int	parse_file(const char *file, t_mlx_data *data)
{
	int		fd;
	char	*line;
	char	**values;
	int		row;

	fd = open_file(file, data);
	row = 0;
	while (1)
	{
		line = get_next_line(fd);
		if (line == NULL)
			break ;
		trim_line(line);
		values = ft_split(line, ' ');
		data->map.cols = ft_arr_len(values);
		data->map.mtx[row] = (int *)malloc(data->map.cols * sizeof(int));
		data->map.colors[row] = (int *)malloc(data->map.cols * sizeof(int));
		if (!data->map.mtx[row] || !data->map.colors[row])
			throw_error_parsing(ERR_MEM, data, values, line);
		fill_matrix(row, data, values);
		free(line);
		free_values(values);
		row++;
	}
	return (close(fd), data->map.rows);
}
