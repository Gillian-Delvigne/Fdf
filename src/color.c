/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gdelvign <gdelvign@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/09 11:27:15 by gdelvign          #+#    #+#             */
/*   Updated: 2024/01/09 11:32:26 by gdelvign         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	get_col_sat(int start, int end, double percentage)
{
	return ((int)((1 - percentage) * start + percentage * end));
}

double	percent(int start, int end, int current)
{
	double	placement;
	double	distance;

	placement = current - start;
	distance = end - start;
	if (distance == 0)
		return (1.0);
	else 
		return (placement / distance);
}

int	interpolate_color(int start_color, int end_color, double percentage)
{
	int	red;
	int	green;
	int	blue;

	red = get_col_sat((start_color >> 16) & 0xFF,
			(end_color >> 16) & 0xFF, percentage);
	green = get_col_sat((start_color >> 8) & 0xFF,
			(end_color >> 8) & 0xFF, percentage);
	blue = get_col_sat(start_color & 0xFF, end_color & 0xFF, percentage);
	return ((red << 16) | (green << 8) | blue);
}
