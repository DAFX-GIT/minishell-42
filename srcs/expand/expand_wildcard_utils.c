/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_wildcard_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 12:57:19 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/17 13:42:50 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expand.h"

void	ft_sort_files_lst(t_list **lst)
{
	t_list	*i;
	t_list	*j;
	char	*tmp;

	if (!lst || !*lst)
		return ;
	i = *lst;
	while (i)
	{
		j = i->next;
		while (j)
		{
			if (ft_strcmp((char *)i->content, (char *)j->content) > 0)
			{
				tmp = i->content;
				i->content = j->content;
				j->content = tmp;
			}
			j = j->next;
		}
		i = i->next;
	}
}

int	ft_set_hide(char **pattern, int i)
{
	int	j;

	j = 0;
	while (pattern[i][j] == B_S || pattern[i][j] == Q_S
			|| pattern[i][j] == Q_D)
		j++;
	if (pattern[i] && pattern[i][j] == '.')
		return (1);
	return (0);
}

void	ft_kill_path(t_list **lst, t_ms *ms)
{
	t_list	*current;
	char	*old;

	current = *lst;
	while (current)
	{
		if (!ft_strncmp(current->content, "./", 2))
		{
			old = current->content;
			current->content = ft_strdup_p(current->content + 2, ms);
			free(old);
		}
		current = current->next;
	}
}

void	ft_addlst_tolst(t_list **lst1, t_list **lst2, t_ms *ms)
{
	t_list	*current;

	current = *lst2;
	while (current)
	{
		ft_lstadd_back(lst1,
			ft_lstnew_p(ft_strdup_p(current->content, ms), ms));
		current = current->next;
	}
}
