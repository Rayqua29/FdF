/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rjacq <rjacq@student.42lyon.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/08 14:32:55 by rjacq             #+#    #+#             */
/*   Updated: 2023/11/08 14:59:13 by rjacq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int	ft_atoi(const char *nptr)
{
	int				i;
	int				sign;
	long long int	longres;
	long long int	tmp;

	i = 0;
	sign = 1;
	longres = 0;
	while (nptr[i] == ' ' || (nptr[i] >= 9 && nptr[i] <= 13))
		i++;
	if (nptr[i] == '+' || nptr[i] == '-')
	{
		if (nptr[i++] == '-')
			sign = -1;
	}
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		tmp = longres;
		longres *= 10;
		longres += nptr[i] - '0';
		if (longres < tmp)
			return (-1);
		i++;
	}
	return (longres * sign);
}
