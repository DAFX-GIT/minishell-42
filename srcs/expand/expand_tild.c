/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_tild.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 13:07:04 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/17 12:10:01 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expand.h"

void	ft_expand_tild(t_list **mid_list, t_ms *ms)
{
	t_list	*current;
	char	*home;
	char	*save;

	current = *mid_list;
	while (current)
	{
		if (current->content[0] == '~' && (current->content[1] == '\0'
				|| current->content[1] == '/'))
		{
			home = ft_get_home(ms);
			save = current->content;
			current->content = ft_strjoin_p(home, current->content + 1, ms);
			free(save);
		}
		current = current->next;
	}
}
