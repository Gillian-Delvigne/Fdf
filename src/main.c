/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/20 10:38:12 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/15 16:54:59 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/fdf.h"

static int	fill_points(t_map *map, t_mlx_data *data)
{
	int	x;
	int	y;
	int	i;

	map->points = ft_calloc((map->cols * map->rows), sizeof(t_point));
	if (!map->points)
		throw_error(ERR_MEM, data);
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
	return (EXIT_SUCCESS);
}

static void	put_1pixel(t_mlx_data *data, t_map *map)
{
	int	color;

	if (map->colors[0][0])
		color = map->colors[0][0];
	else
		color = C_DEFAULT;
	img_pix_put(&data->img, WIN_WIDTH / 2, WIN_HEIGHT / 2, color);
}

// Draw the map on the image 
static void	map_to_img(t_mlx_data *data, t_map *map)
{
	int	i;

	fill_points(map, data);
	map->length = map->cols * map->rows;
	i = 0;
	if (data->map.length == 0)
		throw_error(ERR_MAP, data);
	if (map->rows == 1 && map->cols == 1)
		put_1pixel(data, map);
	else
	{
		while (i < map->length)
		{
			isometric_projection(&map->points[i], &map->z_scale);
			i++;
		}
		scale_map(map, map->points, WIN_WIDTH, WIN_HEIGHT);
		center_map(map, map->points, WIN_WIDTH, WIN_HEIGHT);
		rotate(map);
		draw_map_lines(data, map->points, map->cols, map->rows);
	}
	free(map->points);
	map->points = NULL;
}

int	draw(t_mlx_data *data)
{
	if (!data->win)
		throw_error(ERR_WIN, data);
	map_to_img(data, &data->map);
	mlx_put_image_to_window(data->mlx, data->win, data->img.mlx_img, 0, 0);
	return (EXIT_SUCCESS);
}

int	main(int argc, char const *argv[])
{
	t_mlx_data	data;

	if (argc != 2)
		throw_error(ERR_ARGS, &data);
	fdf_init(&data);
	map_init(argv[1], &data);
	parse_file(argv[1], &data);
	create_img(&data);
	mlx_hook(data.win, ON_KEYDOWN, 0, handle_key_events, &data);
	mlx_hook(data.win, ON_MOUSEDOWN, 0, handle_mouse_events, &data);
	mlx_hook(data.win, ON_DESTROY, 0, close_window, &data);
	if (mlx_loop_hook(data.mlx, &draw, &data))
		return (close_window(&data));
	mlx_loop(data.mlx);
	return (EXIT_SUCCESS);
}
