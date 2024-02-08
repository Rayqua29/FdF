/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rjacq <rjacq@student.42lyon.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/14 11:19:07 by rjacq             #+#    #+#             */
/*   Updated: 2023/11/14 11:29:05 by rjacq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	power(int n)
{
	int	pw;

	pw = 1;
	while (n >= 10)
	{
		pw *= 10;
		n /= 10;
	}
	return (pw);
}

void	ft_putnbr_fd(int n, int fd)
{
	int	pw;
	int	tmp;

	if (n == -2147483648)
		write(fd, "-2147483648", 11);
	else
	{
		if (n < 0)
		{
			n *= -1;
			write(fd, "-", 1);
		}
		pw = power(n);
		while (pw > 0)
		{
			tmp = (n / pw) + '0';
			write(fd, &tmp, 1);
			n %= pw;
			pw /= 10;
		}
	}
}
