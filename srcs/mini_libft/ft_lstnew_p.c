/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew_p.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 16:54:08 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/16 16:54:17 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_libft.h"

t_list	*ft_lstnew_p(char *content, t_ms *ms)
{
	t_list	*new_node;

	new_node = malloc(sizeof(t_list));
	if (!new_node)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	new_node->content = content;
	new_node->next = NULL;
	return (new_node);
}
