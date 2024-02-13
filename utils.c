/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rjacq < rjacq@student.42lyon.fr >          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/29 11:01:41 by rjacq             #+#    #+#             */
/*   Updated: 2024/02/13 15:04:16 by rjacq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"
#include "stdio.h"

void	crop(int *a, int *b)
{
	int	p[2];
	int	q[2];

	if (a[0] >= 0 && a[0] < 1920 && a[1] >= 0 && a[1] < 1080)
		return ;
	p[0] = (a[0] >= 1920) * 1919 + a[0] * (a[0] >= 0 && a[0] < 1920);
	q[1] = (a[1] >= 1080) * 1079 + a[1] * (a[1] >= 0 && a[1] < 1080);
	p[1] = (fabs((float)(b[0] - p[0])) / fabs((float)(a[0] - b[0])))
		* fabs((float)(a[1] - b[1]));
	q[0] = (fabs((float)(b[1] - q[1])) / fabs((float)(a[1] - b[1])))
		* fabs((float)(a[0] - b[0]));
	p[1] = b[1] - p[1] * (b[1] > a[1]) + p[1] * (b[1] < a[1]);
	q[0] = b[0] - q[0] * (b[0] > a[0]) + q[0] * (b[0] < a[0]);
	if (p[1] >= 0 && p[1] < 1080)
	{
		a[0] = p[0];
		a[1] = p[1];
		return ;
	}
	if (q[0] >= 0 && q[0] < 1920)
	{
		a[0] = q[0];
		a[1] = q[1];
		return ;
	}
}

int	ft_islastdigit(char *str, int i)
{
	if ((str[i + 1] == ' ' || str[i + 1] == '\n' || str[i + 1] == '\0')
		&& ft_isdigit(str[i]))
		return (1);
	return (0);
}

void	put_pixel(t_data *data, int x, int y, int color)
{
	char	*dst;

	dst = data->addr + (y * data->line_length + x * (data->bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}

void	free_str_tab(char **str_tab)
{
	size_t	i;

	i = 0;
	while (str_tab[i] != NULL)
	{
		free(str_tab[i]);
		i++;
	}
	free(str_tab);
}

void	free_map(int **map, int size)
{
	ssize_t	i;

	i = 0;
	while (i < size)
	{
		free(map[i]);
		i++;
	}
	free(map);
}
