/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmapi.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rjacq <rjacq@student.42lyon.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/14 10:37:04 by rjacq             #+#    #+#             */
/*   Updated: 2023/11/14 10:59:37 by rjacq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strmapi(char const *s, char (*f)(unsigned int, char))
{
	char	*dest;
	int		index;

	index = 0;
	dest = malloc(sizeof (char) * (ft_strlen(s) + 1));
	if (dest == NULL)
		return (dest);
	dest[ft_strlen(s)] = '\0';
	while (s[index])
	{
		dest[index] = (*f)(index, (char)s[index]);
		index++;
	}
	return (dest);
}
