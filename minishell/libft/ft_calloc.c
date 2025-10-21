/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyan <kyan@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/20 15:34:16 by kyan              #+#    #+#             */
/*   Updated: 2025/08/14 10:27:41 by kyan             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_calloc(size_t num_elements, size_t size)
{
	void	*new;
	size_t	i;

	if (size != 0 && (num_elements * size) > (size_t)-1)
		return (NULL);
	new = (void *)malloc(num_elements * size);
	if (!new)
		return (NULL);
	i = 0;
	while (i < (num_elements * size))
	{
		*(unsigned char *)(new + i) = 0;
		i++;
	}
	return (new);
}
