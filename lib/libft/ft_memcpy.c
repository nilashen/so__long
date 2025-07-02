/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/10 11:07:44 by nashena           #+#    #+#             */
/*   Updated: 2025/03/19 14:01:15 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	unsigned char	*temp_dst;
	unsigned char	*temp_src;
	size_t			dst_index;
	size_t			src_index;

	temp_dst = (unsigned char *)dst;
	temp_src = (unsigned char *)src;
	if (dst == NULL && src == NULL)
		return (NULL);
	if (n == 0)
		return (dst);
	dst_index = 0;
	src_index = 0;
	while (n > 0)
	{
		if (*(temp_dst + dst_index) != *(temp_src + src_index))
			*(temp_dst + dst_index) = *(temp_src + src_index);
		dst_index++;
		src_index++;
		n--;
	}
	return (dst);
}
