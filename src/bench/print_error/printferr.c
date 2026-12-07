/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   printferr.c                                       :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: paziehen <paziehen@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/07 17:03:56 by paziehen         #+#    #+#              */
/*   Updated: 2026/12/07 17:33:04 by paziehen        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "bench.h"

int	printerr_format(va_list *ap, char identifier)
{
	if (identifier == 'c')
		return (printerr_char((unsigned char)va_arg(*ap, int)));
	else if (identifier == 's')
		return (printerr_string(va_arg(*ap, char *)));
	else if (identifier == 'd' || identifier == 'i')
		return (printerr_signed_number(va_arg(*ap, int)));
	else if (identifier == 'u')
		return (printerr_number((unsigned long long)va_arg(*ap, unsigned int)));
	else if (identifier == '%')
		return (write(2, "%", 1));
	else
		return (-1);
}

int	printferr(const char *format, ...)
{
	va_list	ap;
	int		count;
	int		format_error;

	va_start(ap, format);
	count = 0;
	format_error = 0;
	while (*format)
	{
		if (*format == '%')
		{
			format_error = printerr_format(&ap, *++format);
			if (format_error == -1)
				return (va_end(ap), format_error);
			count += format_error;
		}
		else
			count += write(2, format, 1);
		if (*format)
			format++;
	}
	return (va_end(ap), count);
}
