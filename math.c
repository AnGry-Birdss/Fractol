/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   math.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yel-arib <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/02 18:45:03 by yel-arib          #+#    #+#             */
/*   Updated: 2025/04/02 18:45:06 by yel-arib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

double	map(double pre_scale, double min, double max, double old_max)
{
	return ((max - min) * pre_scale / old_max + min);
}

t_cmplx	sum_cmplx(t_cmplx z1, t_cmplx z2)
{
	t_cmplx	res;

	res.x = z1.x + z2.x;
	res.y = z1.y + z2.y;
	return (res);
}

t_cmplx	sqrt_cmplx(t_cmplx z)
{
	t_cmplx	res;

	res.x = (z.x * z.x) - (z.y * z.y);
	res.y = 2 * z.x * z.y;
	return (res);
}
