/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yel-arib <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/02 18:43:38 by yel-arib          #+#    #+#             */
/*   Updated: 2025/04/02 18:43:43 by yel-arib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

int	handle_key(int keysym, t_fract *fract)
{
	if (keysym == ESC_KEY)
		handle_close(fract);
	else if (keysym == LEFT_KEY)
		fract->shift_x -= (0.5 * fract->zoom);
	else if (keysym == RIGHT_KEY)
		fract->shift_x += (0.5 * fract->zoom);
	else if (keysym == UP_KEY)
		fract->shift_y -= (0.5 * fract->zoom);
	else if (keysym == DOWN_KEY)
		fract->shift_y += (0.5 * fract->zoom);
	else if (keysym == ADD_KEY)
		fract->def_iter += 10;
	else if (keysym == MINUS_KEY || keysym == SUBTRACT_KEY)
		fract->def_iter -= 10;
	fract_render(fract);
	return (0);
}

int	handle_mouse(int button, int x, int y, t_fract *fract)
{
	(void)x;
	(void)y;
	if (button == Button5)
		fract->zoom *= 1.05;
	else if (button == Button4)
		fract->zoom *= 0.95;
	fract_render(fract);
	return (0);
}

int	handle_close(t_fract *fract)
{
	mlx_destroy_image(fract->mlx_connection, fract->img.img_ptr);
	mlx_destroy_window(fract->mlx_connection, fract->mlx_window);
	mlx_destroy_display(fract->mlx_connection);
	free(fract->mlx_connection);
	exit(EXIT_SUCCESS);
}

int	julia_track(int x, int y, t_fract *fract)
{
	if (!ft_strncmp(fract->name, "julia", 5))
	{
		fract->julia_x = (map(x, -2, 2, WIDTH) * fract->zoom) + fract->shift_x;
		fract->julia_y = (map(y, 2, -2, HEIGHT) * fract->zoom) + fract->shift_y;
	}
	fract_render(fract);
	return (0);
}
