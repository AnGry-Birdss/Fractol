/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yel-arib <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/02 18:45:13 by yel-arib          #+#    #+#             */
/*   Updated: 2025/04/02 18:45:15 by yel-arib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static void	ft_put_pxl(int x, int y, t_image *img, int color)
{
	int	offset;

	offset = (y * img->line_len) + (x * (img->bpp / 8));
	*(unsigned int *)(img->pixl_ptr + offset) = color;
}

static void	mandel_to_jul(t_cmplx *z, t_cmplx *c, t_fract *fract)
{
	if (!ft_strncmp(fract->name, "julia", 5))
	{
		c->x = fract->julia_x;
		c->y = fract->julia_y;
	}
	else
	{
		c->x = z->x;
		c->y = z->y;
	}
}

static void	handle_pix(int x, int y, t_fract *fract)
{
	int		color;
	int		i;
	t_cmplx	z;
	t_cmplx	c;

	i = 0;
	z.x = (fract->zoom * map(x, -2, 2, WIDTH)) + fract->shift_x;
	z.y = (fract->zoom * map(y, -2, 2, HEIGHT)) + fract->shift_y;
	mandel_to_jul(&z, &c, fract);
	while (i < fract->def_iter)
	{
		z = sum_cmplx(sqrt_cmplx(z), c);
		if ((z.x * z.x) + (z.y * z.y) > fract->esc_val)
		{
			color = map(i, DEEP_BLUE, ACID_LIME, fract->def_iter);
			ft_put_pxl(x, y, &fract->img, color);
			return ;
		}
		++i;
	}
	ft_put_pxl(x, y, &fract->img, BLACK);
}

void	fract_render(t_fract *fract)
{
	int	x;
	int	y;

	y = -1;
	while (++y < HEIGHT)
	{
		x = -1;
		while (++x < WIDTH)
		{
			handle_pix(x, y, fract);
		}
	}
	mlx_put_image_to_window(fract->mlx_connection, fract->mlx_window,
		fract->img.img_ptr, 0, 0);
}
