/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rjacq <rjacq@student.42lyon.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/08 15:01:11 by rjacq             #+#    #+#             */
/*   Updated: 2023/11/08 15:19:42 by rjacq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*res;
	size_t	i;

	i = nmemb * size;
	if (i != 0 && (i / nmemb != size || i / size != nmemb))
		return (NULL);
	res = malloc(nmemb * size);
	if (res == NULL)
		return (res);
	ft_bzero(res, i);
	return (res);
}
