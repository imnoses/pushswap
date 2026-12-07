/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   printerr_formats.c                                :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: paziehen <paziehen@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/07 17:16:59 by paziehen         #+#    #+#              */
/*   Updated: 2026/12/07 17:34:35 by paziehen        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "bench.h"

int	printerr_char(unsigned char c)
{
	return (write(2, &c, 1));
}

int	printerr_string(const char *s)
{
	size_t	len;

	if (!s)
		return (write(2, "(null)", 6));
	len = -1;
	while (s[++len])
		;
	return (write(2, s, len));
}

int	printerr_signed_number(int nbr)
{
	int					count;
	unsigned long long	number;

	count = 0;
	if (nbr < 0)
	{
		count += write(2, "-", 1);
		number = -(unsigned long long)nbr;
	}
	else
		number = (unsigned long long)nbr;
	return (count += printerr_number(number));
}

int	printerr_number(unsigned long long nbr)
{
	int		count;
	char	*set;

	set = "0123456789";
	count = 0;
	if (nbr >= 10)
		count += printerr_number(nbr / 10);
	return (count += write(2, &set[nbr % 10], 1));
}
