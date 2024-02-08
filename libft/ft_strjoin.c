/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rjacq <rjacq@student.42lyon.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/10 12:46:26 by rjacq             #+#    #+#             */
/*   Updated: 2023/11/10 12:58:47 by rjacq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	char			*s;
	unsigned int	i;
	unsigned int	j;
	unsigned int	s1len;
	unsigned int	s2len;

	i = 0;
	j = 0;
	s1len = ft_strlen(s1);
	s2len = ft_strlen(s2);
	s = malloc((s1len + s2len + 1) * sizeof(char));
	if (s == NULL)
		return (s);
	while (i < s1len)
		s[i++] = (char)s1[j++];
	j = 0;
	while (i < s1len + s2len)
		s[i++] = (char)s2[j++];
	s[i] = '\0';
	return (s);
}
