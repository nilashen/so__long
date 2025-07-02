/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/10 11:07:47 by nashena           #+#    #+#             */
/*   Updated: 2025/03/19 14:37:31 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dst, const void *src, size_t len)
{
	unsigned char		*temp_dst;
	const unsigned char	*temp_src;
	size_t				index;

	if (dst == NULL && src == NULL)
		return (NULL);
	temp_dst = (unsigned char *)dst;
	temp_src = (const unsigned char *)src;
	if (temp_dst < temp_src)
	{
		index = 0;
		while (index < len)
		{
			*(temp_dst + index) = *(temp_src + index);
			index++;
		}
	}
	else
	{
		index = len;
		while (index > 0)
		{
			index--;
			*(temp_dst + index) = *(temp_src + index);
		}
	}
	return (dst);
}
