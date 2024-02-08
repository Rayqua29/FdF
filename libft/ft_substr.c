/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rjacq < rjacq@student.42lyon.fr >          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/10 12:39:02 by rjacq             #+#    #+#             */
/*   Updated: 2024/01/29 10:19:11 by rjacq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	unsigned int	i;
	unsigned int	size;
	char			*dest;

	size = len;
	if (start > ft_strlen(s))
	{
		dest = malloc(sizeof (char));
		if (dest == NULL)
			return (dest);
		dest[0] = '\0';
		return (dest);
	}
	if (len > ft_strlen(s + start))
		size = ft_strlen(s + start);
	dest = malloc(sizeof (char) * (size + 1));
	if (dest == NULL)
		return (dest);
	i = -1;
	while (++i < size && s[i + start])
		dest[i] = (char)s[i + start];
	dest[i] = '\0';
	return (dest);
}
