/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yel-arib <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/02 18:44:39 by yel-arib          #+#    #+#             */
/*   Updated: 2025/04/02 18:44:40 by yel-arib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTOL_H
# define FRACTOL_H

# include "../minilibx-linux/mlx.h"
# include <X11/X.h>
# include <X11/keysym.h>
# include <X11/keysymdef.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

# define ERROR_MESSAGE "Correct your input Please\n"

# define WIDTH 800
# define HEIGHT 800

# define BLACK 0x000000
# define DEEP_BLUE 0x00008B
# define ACID_LIME 0xBFFF00

# define ESC_KEY 0xff1b
# define LEFT_KEY 0xff51
# define UP_KEY 0xff52
# define RIGHT_KEY 0xff53
# define DOWN_KEY 0xff54
# define ADD_KEY 0xffab
# define MINUS_KEY 0x002d
# define SUBTRACT_KEY 0xffad

typedef struct s_cmplx
{
	double	x;
	double	y;
}			t_cmplx;

typedef struct s_image
{
	void	*img_ptr;
	char	*pixl_ptr;
	int		bpp;
	int		endian;
	int		line_len;
}			t_image;

typedef struct s_fract
{
	void	*mlx_connection;
	void	*mlx_window;
	char	*name;
	t_image	img;
	int		def_iter;
	double	esc_val;
	double	zoom;
	double	shift_x;
	double	shift_y;
	double	julia_x;
	double	julia_y;
}			t_fract;

int			ft_strncmp(const char *s1, const char *s2, int n);
void		ft_putstr_fd(char *s, int fd);
double		ft_atodbl(char *s);
double		map(double pre_scale, double min, double max, double old_max);
t_cmplx		sum_cmplx(t_cmplx z1, t_cmplx z2);
t_cmplx		sqrt_cmplx(t_cmplx z);
void		fract_init(t_fract *fract);
void		fract_render(t_fract *fract);
int			handle_key(int keysym, t_fract *fract);
int			handle_mouse(int button, int x, int y, t_fract *fract);
int			handle_close(t_fract *fract);
int			julia_track(int x, int y, t_fract *fract);
#endif