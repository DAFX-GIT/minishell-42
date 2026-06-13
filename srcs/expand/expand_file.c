/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_file.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 14:38:41 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/17 16:06:14 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expand.h"

void	ft_expand_redir(t_redir **redir, t_ms *ms)
{
	t_redir	*current;

	current = *redir;
	while (current)
	{
		ft_expand_file(current, ms);
		current = current->next;
		if (ms->expand_file_err == 1)
			return ;
	}
}

void	ft_expand_file(t_redir *redir, t_ms *ms)
{
	ms->all_list = ft_setup_list();
	ft_lstadd_back(&ms->all_list.head, ft_lstnew_p(redir->file, ms));
	ft_del_the_cringe_dollar_file(redir->file, ms);
	ms->all_list.current = ms->all_list.head;
	ft_do_expand_file_var(ms->all_list.current, ms, &ms->all_list.mid_list);
	if (!ms->all_list.mid_list || !ms->all_list.mid_list->content[0])
	{
		(ft_clear_all_lst(&ms->all_list), free(redir->file));
		redir->file = NULL;
		return (ft_ambigous_err(redir, ms));
	}
	ft_expand_tild(&ms->all_list.mid_list, ms);
	ms->all_list.current = ms->all_list.mid_list;
	ft_do_expand_wild(ms->all_list.current, &ms->all_list.new_list, ms);
	if (ms->all_list.new_list->next)
	{
		(ft_clear_all_lst(&ms->all_list), free(redir->file));
		redir->file = NULL;
		return (ft_ambigous_err(redir, ms));
	}
	ms->expand_file_err = 0;
	free(redir->file);
	redir->file = ft_remove_sentinels(ms->all_list.new_list->content, ms);
	ft_clear_all_lst(&ms->all_list);
}

void	ft_do_expand_file_var(t_list *head, t_ms *ms, t_list **mid_list)
{
	head->content = ft_quote_to_sentinel(head->content, ms);
	if (ft_as_var_to_exp(head->content))
		ft_expand_file_var(head->content, ms, mid_list);
	else
		ft_lstadd_back(mid_list, ft_lstnew_p(ft_strdup(head->content), ms));
}
