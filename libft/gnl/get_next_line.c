/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rjacq < rjacq@student.42lyon.fr >          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/24 15:26:37 by rjacq             #+#    #+#             */
/*   Updated: 2024/01/29 10:18:04 by rjacq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*ft_realloc(char *p1, char *p2, size_t msize)
{
	size_t	i;
	size_t	j;
	char	*dst;

	i = 0;
	j = 0;
	dst = malloc(sizeof (char) * (msize + 1));
	if (!dst)
		return (free(p1), NULL);
	dst[msize] = '\0';
	if (p1)
	{
		while (p1[i])
		{
			dst[i] = p1[i];
			i++;
		}
	}
	while (i + j < msize)
	{
		dst[i + j] = p2[j];
		j++;
	}
	free(p1);
	return (dst);
}

static void	ft_substr(char *dst, size_t len)
{
	size_t	i;

	i = 0;
	while (len + i < BUFFER_SIZE)
	{
		dst[i] = dst[i + len];
		i++;
	}
	while (i < BUFFER_SIZE)
		dst[i++] = '\0';
}

static char	*ft_append(char *buf, char *str, size_t *len)
{
	size_t	i;

	i = 0;
	while (buf[i] && buf[i] != '\n' && i < BUFFER_SIZE)
		i++;
	(*len) += i;
	if (buf[i] == '\n')
		str = ft_realloc(str, buf, ++(*len));
	else
		str = ft_realloc(str, buf, (*len));
	if (str == NULL)
		return (NULL);
	ft_substr(buf, ++i);
	return (str);
}

char	*get_next_line(int fd)
{
	char		*str;
	static char	buf[BUFFER_SIZE];
	int			rvalue;
	size_t		len;

	len = 0;
	str = NULL;
	rvalue = 1;
	if (fd < 0)
		return (NULL);
	if (!buf[0])
		rvalue = read(fd, buf, BUFFER_SIZE);
	while (rvalue > 0)
	{
		str = ft_append(buf, str, &len);
		if (str == NULL)
			return (NULL);
		if (str[len - 1] == '\n')
			return (str);
		rvalue = read(fd, buf, BUFFER_SIZE);
	}
	if (rvalue < 0)
		return (ft_substr(buf, BUFFER_SIZE), free(str), NULL);
	return (str);
}
