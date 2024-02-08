/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_vars.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rjacq < rjacq@student.42lyon.fr >          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/25 17:18:18 by rjacq             #+#    #+#             */
/*   Updated: 2024/02/05 22:38:56 by rjacq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

static void	get_map_size(int size[2], char *argv)
{
	int		i;
	int		fd;
	char	*line;

	i = -1;
	size[0] = 0;
	size[1] = 0;
	fd = open(argv, O_RDONLY);
	if (fd == -1)
		return ;
	line = get_next_line(fd);
	while (line && line[++i] && line[i] != '\n')
		size[0] += ft_islastdigit(line, i);
	while (line)
	{
		free(line);
		line = get_next_line(fd);
		if (errno == 12)
		{
			size[1] = 0;
			return ((void)close(fd));
		}
		size[1]++;
	}
	close(fd);
}

static int	get_value(int fd, int *map, int size[2], int i)
{
	char	*buf;
	char	**map_char;
	int		j;

	buf = get_next_line(fd);
	if (!buf)
		return (free(map), (void)close(fd), 1);
	map_char = ft_split(buf, ' ');
	if (!map_char)
		return (free(map), (void)close(fd), free(buf), 1);
	j = -1;
	while (map_char[++j] && (ft_isdigit(map_char[j][0]) || \
		(map_char[j][0] == '-' && ft_isdigit(map_char[j][1]))))
		map[i * size[0] + j] = ft_atoi(map_char[j]);
	free(buf);
	free_str_tab(map_char);
	if (j != size[0])
		return (free(map), (void)close(fd), 1);
	return (0);
}

static int	*get_map(char *filename, int size[2])
{
	int		*map;
	int		fd;
	int		i;

	get_map_size(size, filename);
	if (size[0] * size[1] == 0)
		return (NULL);
	fd = open(filename, O_RDONLY);
	if (fd == -1)
		return (NULL);
	map = malloc(sizeof (int) * (size[0] * size[1]));
	if (!map)
		return (NULL);
	i = -1;
	while (++i < size[1])
		if (get_value(fd, map, size, i))
			return (NULL);
	close(fd);
	return (map);
}

static int	**map_xyz(t_vars *vars, char *filename)
{
	int	i;
	int	*map;
	int	**map_vertex;

	i = 0;
	map = get_map(filename, vars->size);
	if (!map)
		return (NULL);
	map_vertex = malloc(sizeof (int *) * (vars->size[0] * vars->size[1]));
	if (!map_vertex)
		return (free(map), NULL);
	while (i < vars->size[0] * vars->size[1])
	{
		map_vertex[i] = malloc(sizeof (int) * 3);
		if (!map_vertex[i])
			return (free(map), free_map(map_vertex, i), NULL);
		map_vertex[i][0] = i % vars->size[0];
		map_vertex[i][1] = i / vars->size[0];
		map_vertex[i][2] = map[i];
		i++;
	}
	free(map);
	return (map_vertex);
}

int	vars_init(t_vars *vars, char *filename)
{
	vars->zoom = 20;
	vars->event = 0;
	vars->map = map_xyz(vars, filename);
	if (!vars->map)
		return ((void)write(2, "Map error\n", 10), 1);
	vars->mlx = mlx_init();
	if (!vars->mlx)
		return (free_map(vars->map, vars->size[0] * vars->size[1]),
			(void)write(2, "MLX initialisation error\n", 25), 1);
	vars->win = mlx_new_window(vars->mlx, 1920, 1080, "FdF");
	if (!vars->win)
		return (free_map(vars->map, vars->size[0] * vars->size[1]),
			mlx_destroy_display(vars->mlx),
			free(vars->mlx), (void)write(2, "Window error\n", 13), 1);
	vars->img.img = mlx_new_image(vars->mlx, 1920, 1080);
	if (vars->img.img)
		vars->img.addr = mlx_get_data_addr(vars->img.img,
				&vars->img.bits_per_pixel, &vars->img.line_length,
				&vars->img.endian);
	if (!vars->img.img || !vars->img.addr)
		destroy(vars);
	return (0);
}
