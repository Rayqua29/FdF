/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   destroy.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rjacq < rjacq@student.42lyon.fr >          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/30 18:50:28 by rjacq             #+#    #+#             */
/*   Updated: 2024/02/05 22:14:06 by rjacq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void	destroy(t_vars *vars)
{
	if (vars->img.img)
		mlx_destroy_image(vars->mlx, vars->img.img);
	mlx_destroy_window(vars->mlx, vars->win);
	mlx_destroy_display(vars->mlx);
	free_map(vars->map, vars->size[0] * vars->size[1]);
	free(vars->mlx);
	write(2, "Image Error\n", 12);
	exit(1);
}

int	destroy_key(int keycode, t_vars *vars)
{
	if (keycode == XK_Escape)
	{
		mlx_destroy_image(vars->mlx, vars->img.img);
		mlx_destroy_window(vars->mlx, vars->win);
		mlx_destroy_display(vars->mlx);
		free_map(vars->map, vars->size[0] * vars->size[1]);
		free(vars->mlx);
		exit(1);
	}
	return (0);
}

int	destroy_close(t_vars *vars)
{
	mlx_destroy_image(vars->mlx, vars->img.img);
	mlx_destroy_window(vars->mlx, vars->win);
	mlx_destroy_display(vars->mlx);
	free_map(vars->map, vars->size[0] * vars->size[1]);
	free(vars->mlx);
	exit(1);
}
