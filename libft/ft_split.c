/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rjacq <rjacq@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/13 12:12:37 by rjacq             #+#    #+#             */
/*   Updated: 2023/11/13 20:10:07 by rjacq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	wordcount(char const *s, char c)
{
	int	i;
	int	count;

	count = 0;
	i = 0;
	if (s[i] && s[i] != c)
		count = 1;
	while (s[i])
	{
		if (s[i] == c && s[i + 1] != c && s[i + 1])
			count++;
		i++;
	}
	return (count);
}

static int	charcount(char const *s, char c, int *index)
{
	int	count;

	count = 0;
	while (s[*index] == c)
		(*index)++;
	while (s[*index] && s[*index] != c)
	{
		count++;
		(*index)++;
	}
	return (count);
}

static void	fillchar(char const *s, char **d, char c)
{
	int	i;
	int	j;
	int	index;
	int	nbchar;

	i = 0;
	index = 0;
	while (i < wordcount(s, c))
	{
		nbchar = charcount(s, c, &index);
		index -= nbchar;
		j = 0;
		while (j < nbchar)
		{
			d[i][j] = s[index];
			j++;
			index++;
		}
		i++;
	}
}

static void	freetab(char **c, int index)
{
	while (index >= 0)
	{
		free(c[index]);
		index--;
	}
	free(c);
}

char	**ft_split(char const *s, char c)
{
	char	**dest;
	int		i;
	int		j;
	int		nbchar;

	dest = malloc(sizeof (char *) * (wordcount(s, c) + 1));
	if (dest == NULL)
		return (dest);
	dest[wordcount(s, c)] = NULL;
	i = 0;
	j = 0;
	while (i < wordcount(s, c))
	{
		nbchar = charcount(s, c, &j);
		dest[i] = malloc(sizeof (char) * (nbchar + 1));
		if (dest[i] == NULL)
		{
			freetab(dest, i);
			return (NULL);
		}
		dest[i][nbchar] = '\0';
		i++;
	}
	fillchar(s, dest, c);
	return (dest);
}
