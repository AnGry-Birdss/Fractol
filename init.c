/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yel-arib <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/02 18:45:22 by yel-arib          #+#    #+#             */
/*   Updated: 2025/04/02 18:45:24 by yel-arib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static void	malloc_error(void)
{
	perror("Memory all. error");
	exit(EXIT_FAILURE);
}

static void	data_init(t_fract *fract)
{
	fract->esc_val = 50;
	fract->def_iter = 20;
	fract->shift_x = 0.0;
	fract->shift_y = 0.0;
	fract->zoom = 1.5;
}

static void	event_init(t_fract *fract)
{
	mlx_hook(fract->mlx_window, KeyPress, KeyPressMask, handle_key, fract);
	mlx_hook(fract->mlx_window, ButtonPress, ButtonPressMask, handle_mouse,
		fract);
	mlx_hook(fract->mlx_window, DestroyNotify, StructureNotifyMask,
		handle_close, fract);
	mlx_hook(fract->mlx_window, MotionNotify, PointerMotionMask, julia_track,
		fract);
}

void	fract_init(t_fract *fract)
{
	fract->mlx_connection = mlx_init();
	if (fract->mlx_connection == NULL)
		malloc_error();
	fract->mlx_window = mlx_new_window(fract->mlx_connection, WIDTH, HEIGHT,
			fract->name);
	if (fract->mlx_window == NULL)
	{
		mlx_destroy_display(fract->mlx_connection);
		free(fract->mlx_connection);
		malloc_error();
	}
	fract->img.img_ptr = mlx_new_image(fract->mlx_connection, WIDTH, HEIGHT);
	if (fract->img.img_ptr == NULL)
	{
		mlx_destroy_window(fract->mlx_connection, fract->mlx_window);
		mlx_destroy_display(fract->mlx_connection);
		free(fract->mlx_connection);
		malloc_error();
	}
	fract->img.pixl_ptr = mlx_get_data_addr(fract->img.img_ptr, &fract->img.bpp,
			&fract->img.line_len, &fract->img.endian);
	event_init(fract);
	data_init(fract);
}
