/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 11:29:45 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 12:09:36 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "free.h"

void	free_main_loop(t_ms *ms)
{
	if (ms->node)
	{
		ft_free_ast(ms->node);
		ms->node = NULL;
	}
	if (ms->tokens)
	{
		ft_free_token(ms->tokens);
		ms->tokens = NULL;
	}
	if (ms->tmp)
	{
		ft_free_env(ms->tmp);
		ms->tmp = NULL;
	}
	if (ms->cmd)
	{
		free(ms->cmd);
		ms->cmd = NULL;
	}
	if (ms->line)
	{
		free(ms->line);
		ms->line = NULL;
	}
}

void	free_all(t_ms *ms)
{
	int	i;

	i = 0;
	soft_exit(ms);
	free_main_loop(ms);
	if (ms->envll)
		ft_free_env(ms->envll);
	if (ms->envp)
	{
		while (ms->envp[i])
			free(ms->envp[i++]);
		free(ms->envp);
	}
	if (ms->path)
		free(ms->path);
	if (ms->all_list.head)
		ft_lstclear(&ms->all_list.head, free);
	if (ms->all_list.mid_list)
		ft_lstclear(&ms->all_list.mid_list, free);
	if (ms->all_list.new_list)
		ft_lstclear(&ms->all_list.new_list, free);
}	

void	free_all_exit(t_ms *ms)
{
	free_all(ms);
	exit(ms->l_e_s);
}
