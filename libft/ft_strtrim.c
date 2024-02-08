/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rjacq <rjacq@student.42lyon.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/10 12:59:24 by rjacq             #+#    #+#             */
/*   Updated: 2023/11/10 13:27:03 by rjacq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_strstart(char const *s1, char const *set)
{
	int	i;
	int	j;
	int	count;

	i = 0;
	count = 0;
	while (s1[i])
	{
		j = 0;
		while (set[j])
		{
			if (s1[i] == set[j])
			{
				count++;
				break ;
			}
			j++;
		}
		if (set[j] == 0)
			return (count);
		i++;
	}
	return (count);
}

static int	ft_strend(char const *s1, char const *set)
{
	int	i;
	int	j;
	int	count;

	i = ft_strlen(s1) - 1;
	count = 0;
	while (s1[i])
	{
		j = 0;
		while (set[j])
		{
			if (s1[i] == set[j])
			{
				count++;
				break ;
			}
			j++;
		}
		if (set[j] == 0)
			return (count);
		i--;
	}
	return (count);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	char	*dest;
	int		start;
	int		end;
	int		i;
	int		j;

	end = ft_strend(s1, set);
	start = ft_strstart(s1, set);
	if (start == (int)ft_strlen(s1))
		dest = malloc(sizeof (char));
	else
		dest = malloc(sizeof (char) * (ft_strlen(s1) - end - start + 1));
	if (dest == NULL)
		return (dest);
	i = start;
	j = 0;
	while (i < (int)(ft_strlen(s1) - end))
	{
		dest[j] = (char)s1[i];
		j++;
		i++;
	}
	dest[j] = '\0';
	return (dest);
}
