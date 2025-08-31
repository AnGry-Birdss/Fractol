/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yel-arib <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/02 18:44:45 by yel-arib          #+#    #+#             */
/*   Updated: 2025/04/02 18:44:47 by yel-arib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

int	main(int ac, char **av)
{
	t_fract	fract;

	if ((ac == 2 && !ft_strncmp(av[1], "mandelbrot", 10)) || (ac == 4
			&& !ft_strncmp(av[1], "julia", 5)))
	{
		fract.name = av[1];
		if (!ft_strncmp(fract.name, "julia", 5))
		{
			fract.julia_x = ft_atodbl(av[2]);
			fract.julia_y = ft_atodbl(av[3]);
		}
		fract_init(&fract);
		fract_render(&fract);
		mlx_loop(fract.mlx_connection);
	}
	else
	{
		ft_putstr_fd(ERROR_MESSAGE, STDERR_FILENO);
		exit(EXIT_FAILURE);
	}
}
