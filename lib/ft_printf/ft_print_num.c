/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_num.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 14:10:34 by nashena           #+#    #+#             */
/*   Updated: 2025/03/29 14:40:55 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_id(int num)
{
	int	print_count;

	print_count = 0;
	if (num == -2147483648)
	{
		write (1, "-", 1);
		write (1, "2147483648", 10);
		return (11);
	}
	if (num < 0)
	{
		write(1, "-", 1);
		num = -1 * num;
		print_count++;
	}
	if (num >= 10)
		print_count += ft_print_id(num / 10);
	print_count++;
	num = (num % 10) + 48;
	ft_putchar(num);
	return (print_count);
}
