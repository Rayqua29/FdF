/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rjacq < rjacq@student.42lyon.fr >          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/09 15:47:26 by rjacq             #+#    #+#             */
/*   Updated: 2024/02/09 15:16:33 by rjacq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

static void	draw_line(void *img, int *a, int *b)
{
	int	xycd[4];

	if (a[0] < 0 || a[0] >= 1920 || a[1] < 0 || a[1] >= 1080)
		return ;
	xycd[0] = a[0];
	xycd[1] = a[1];
	xycd[2] = abs(b[0] - a[0]) - abs(b[1] - a[1]);
	while (xycd[0] < 1920 && xycd[0] >= 0 && xycd[1] < 1080 && xycd[1] >= 0)
	{
		if (xycd[0] < 1920 && xycd[0] >= 0 && xycd[1] < 1080 && xycd[1] >= 0)
			put_pixel(img, xycd[0], xycd[1], 0x0FFFFFF);
		if (xycd[0] == b[0] && xycd[1] == b[1])
			break ;
		xycd[3] = xycd[2] * 2;
		if (xycd[3] >= -abs(b[1] - a[1]))
		{
			xycd[2] += -abs(b[1] - a[1]);
			xycd[0] += (a[0] < b[0]) - (a[0] >= b[0]);
		}
		if (xycd[3] <= abs(b[0] - a[0]))
		{
			xycd[2] += abs(b[0] - a[0]);
			xycd[1] += (a[1] < b[1]) - (a[1] >= b[1]);
		}
	}
}

static void	*xyz_to_xy(int *xy, int *xyz, int *size, float zoom)
{
	xy[0] = ((sqrt(2) / 2) * ((xyz[0] - xyz[1]) - (size[0] / 2)
				+ (size[1] / 2))) * zoom + 960;
	xy[1] = (((1 / sqrt(6) * (xyz[0] + xyz[1] - (size[0] / 2) - (size[1] / 2)))
				- (sqrt(2) / sqrt(3) * xyz[2])))
		* zoom + 540;
	return (xy);
}

static void	create_image(t_data *img, t_vars *vars)
{
	int		i;
	int		a[2];
	int		b[2];

	i = 0;
	while (i < vars->size[0] * vars->size[1])
	{
		xyz_to_xy(a, vars->map[i], vars->size, vars->zoom);
		if (i % vars->size[0] < vars->size[0] - 1)
		{
			xyz_to_xy(b, vars->map[i + 1], vars->size, vars->zoom);
			if (!((a[0] >= 1920 && b[0] >= 1920) || (a[0] < 0 && b[0] < 0) || \
					(a[1] >= 1080 && b[1] >= 1080) || (a[1] < 0 && b[1] < 0)))
				draw_line(img, (crop(a, b), a), b);
		}
		xyz_to_xy(a, vars->map[i], vars->size, vars->zoom);
		if (i / vars->size[0] < vars->size[1] - 1)
		{
			xyz_to_xy(b, vars->map[vars->size[0] + i], vars->size, vars->zoom);
			if (!((a[0] >= 1920 && b[0] >= 1920) || (a[0] < 0 && b[0] < 0) || \
				(a[1] >= 1080 && b[1] >= 1080) || (a[1] < 0 && b[1] < 0)))
				draw_line(img, (crop(a, b), a), b);
		}
		i++;
	}
}

static int	scroll_zoom(int mouse_button, int x, int y, t_vars *vars)
{
	(void)x;
	(void)y;
	if ((mouse_button == 4 || mouse_button == 5) && vars->event == 0)
	{
		vars->event = 1;
		printf("zoom_max = %f\n", vars->zoom_max);
		if (mouse_button == 4 && vars->zoom * 1.2 < vars->zoom_max)
			vars->zoom = vars->zoom * 1.2;
		else if (mouse_button == 5 && vars->zoom / 1.2 >= 1)
			vars->zoom = vars->zoom / 1.2;
		mlx_destroy_image(vars->mlx, vars->img.img);
		vars->img.img = mlx_new_image(vars->mlx, 1920, 1080);
		if (vars->img.img)
			vars->img.addr = mlx_get_data_addr(vars->img.img,
					&vars->img.bits_per_pixel, &vars->img.line_length,
					&vars->img.endian);
		if (!vars->img.img || !vars->img.addr)
			destroy(vars);
		create_image(&vars->img, vars);
		mlx_put_image_to_window(vars->mlx, vars->win, vars->img.img, 0, 0);
		vars->event = 0;
	}
	return (0);
}

int	main(int argc, char **argv)
{
	t_vars	vars;

	if (argc != 2)
		return ((void)write(2, "Bad arguments\n", 14), 0);
	if (ft_strncmp(&argv[1][ft_strlen(argv[1]) - 4], ".fdf", 5))
		return ((void)write(2, "Bad file format\n", 16), 0);
	if (vars_init(&vars, argv[1]))
		return (0);
	create_image(&vars.img, &vars);
	mlx_put_image_to_window(vars.mlx, vars.win, vars.img.img, 0, 0);
	mlx_hook(vars.win, 2, 1L << 0, destroy_key, &vars);
	mlx_hook(vars.win, 17, (1L << 17), destroy_close, &vars);
	mlx_mouse_hook(vars.win, scroll_zoom, &vars);
	mlx_loop(vars.mlx);
}
