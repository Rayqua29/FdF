/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rjacq < rjacq@student.42lyon.fr >          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/29 10:16:44 by rjacq             #+#    #+#             */
/*   Updated: 2024/02/09 15:44:50 by rjacq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FDF_H
# define FDF_H

# include "mlx_linux/mlx.h"
# include "libft/libft.h"
# include <math.h>
# include <fcntl.h>
# include <stdlib.h>
# include <X11/keysym.h>
# include <errno.h>
# include <string.h>
# include <stdio.h>

typedef struct s_data
{
	void	*img;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
}				t_data;

typedef struct s_vars
{
	int		event;
	int		size[2];
	int		**map;
	void	*mlx;
	void	*win;
	float	zoom;
	float	zoom_max;
	t_data	img;
}				t_vars;

int		destroy_close(t_vars *vars);
int		ft_islastdigit(char *str, int i);
int		destroy_key(int keycode, t_vars *vars);
int		vars_init(t_vars *vars, char *filename);
void	crop(int *a, int *b);
void	destroy(t_vars *vars);
void	free_str_tab(char **str_tab);
void	free_map(int **map, int size);
void	put_pixel(t_data *data, int x, int y, int color);

#endif
