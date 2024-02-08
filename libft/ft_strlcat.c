/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rjacq <rjacq@student.42lyon.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/07 16:15:08 by rjacq             #+#    #+#             */
/*   Updated: 2023/11/08 10:35:07 by rjacq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	dst_size;
	size_t	src_size;
	size_t	index;

	src_size = ft_strlen(src);
	if (size == 0)
		return (src_size);
	dst_size = ft_strlen(dst);
	index = 0;
	while (dst_size >= 0 && src[index] != '\0' && dst_size + index < size - 1)
	{
		dst[dst_size + index] = src[index];
		index++;
	}
	dst[dst_size + index] = '\0';
	if ((dst_size + index <= size - 1) || dst_size == 0)
		return (dst_size + src_size);
	return (src_size + size);
}
