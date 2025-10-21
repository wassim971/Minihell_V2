/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyan <kyan@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 15:37:14 by kyan              #+#    #+#             */
/*   Updated: 2025/08/14 16:04:18 by kyan             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*first_node;
	t_list	*current;
	t_list	*new_node;

	if (!lst || !f || !del)
		return (NULL);
	first_node = ft_lstnew(f(lst->content));
	if (!first_node)
		return (NULL);
	current = first_node;
	first_node = first_node->next;
	while (lst)
	{
		new_node = (*f)(new_node->content);
		if (!new_node)
		{
			ft_lstclear(&new_node, del);
			return (NULL);
		}
		current->next = new_node;
		current = new_node;
		lst = lst->next;
	}
	return (new_node);
}
