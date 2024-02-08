/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rjacq <rjacq@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/13 20:10:50 by rjacq             #+#    #+#             */
/*   Updated: 2023/11/13 21:44:33 by rjacq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	nblen(int n)
{
	int	i;
	int	sign;

	i = 1;
	sign = 0;
	if (n == -2147483648)
		return (11);
	if (n < 0)
	{
		n *= -1;
		sign = 1;
	}
	while (n >= 10)
	{
		n /= 10;
		i++;
	}
	return (i + sign);
}

static void	strfill(char *s, int n, int count, int i)
{
	while (count > i)
	{
		s[--count] = (n % 10) + '0';
		n /= 10;
	}
}

char	*ft_itoa(int n)
{
	char	*dest;
	int		count;
	int		i;

	count = nblen(n);
	i = 0;
	dest = malloc(sizeof (char) * (count + 1));
	if (dest == NULL)
		return (dest);
	dest[count] = '\0';
	if (n < 0)
	{
		n *= -1;
		dest[0] = '-';
		i++;
		if (n == -2147483648)
		{
			n++;
			n *= -1;
			dest[--count] = '8';
			n /= 10;
		}
	}
	strfill(dest, n, count, i);
	return (dest);
}
