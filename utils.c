/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rjacq < rjacq@student.42lyon.fr >          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/29 11:01:41 by rjacq             #+#    #+#             */
/*   Updated: 2024/02/07 11:28:14 by rjacq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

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
