/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/07 11:29:22 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/13 14:39:19 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expand.h"

void	ft_expand(t_ast_node *ast, t_ms *ms)
{
	if (ast->type == NODE_CMD)
		ft_do_expand(ast, ms);
	if (ast->redir)
		ft_expand_redir(&ast->redir, ms);
}

void	ft_do_expand(t_ast_node *ast, t_ms *ms)
{
	char		**new_args;

	ms->all_list = ft_setup_list();
	ft_del_the_cringe_dollar(ast->args, ms);
	ft_create_list(&ms->all_list.head, ast->args, ms);
	ms->all_list.current = ms->all_list.head;
	while (ms->all_list.current)
	{
		ft_do_expand_var(ms->all_list.current, ms, &ms->all_list.mid_list);
		ms->all_list.current = ms->all_list.current->next;
	}
	ft_expand_tild(&ms->all_list.mid_list, ms);
	ms->all_list.current = ms->all_list.mid_list;
	while (ms->all_list.current)
	{
		ft_do_expand_wild(ms->all_list.current, &ms->all_list.new_list, ms);
		ms->all_list.current = ms->all_list.current->next;
	}
	new_args = ft_trsfm_list_in_args(&ms->all_list.new_list, ms);
	ft_free_tab(ast->args);
	ft_clear_all_lst(&ms->all_list);
	ast->args = new_args;
}

void	ft_clear_all_lst(t_all_list *lst)
{
	if (lst->new_list)
		ft_lstclear(&lst->new_list, free);
	if (lst->mid_list)
		ft_lstclear(&lst->mid_list, free);
	if (lst->head)
		ft_lstclear(&lst->head, free);
}

void	ft_do_expand_wild(t_list *mid_list, t_list **new_list, t_ms *ms)
{
	if (ft_as_wild_to_exp(mid_list->content)
		&& !ft_is_assignement(mid_list->content))
		ft_expand_wild_back(mid_list->content, new_list, ms);
	else
		ft_lstadd_back(new_list,
			ft_lstnew_p(ft_strdup_p(mid_list->content, ms), ms));
}

void	ft_do_expand_var(t_list *head, t_ms *ms, t_list **mid_list)
{
	head->content = ft_quote_to_sentinel(head->content, ms);
	if (ft_as_var_to_exp(head->content))
		ft_expand_var(head->content, ms, mid_list);
	else
		ft_lstadd_back(mid_list,
			ft_lstnew_p(ft_strdup_p(head->content, ms), ms));
}
