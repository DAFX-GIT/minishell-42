/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 13:32:44 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/17 13:32:51 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

void	restore_std(int bk_stdin, int bk_stdout)
{
	if (bk_stdin != -1)
	{
		dup2(bk_stdin, STDIN_FILENO);
		close(bk_stdin);
	}
	if (bk_stdout != -1)
	{
		dup2(bk_stdout, STDOUT_FILENO);
		close(bk_stdout);
	}
}

int	redir_bk(t_ast_node *node, t_ms *ms)
{
	ms->bk_fd[0] = -1;
	ms->bk_fd[1] = -1;
	if (node->redir)
	{
		ms->bk_fd[0] = dup(STDIN_FILENO);
		ms->bk_fd[1] = dup(STDOUT_FILENO);
		if (handle_redir(node, ms) == EXIT_FAILURE)
			return (restore_std(ms->bk_fd[0], ms->bk_fd[1]), 1);
	}
	return (0);
}

int	exec_builtin(t_ast_node *node, t_ms *ms)
{
	if (redir_bk(node, ms))
		return (1);
	ms->l_e_s = choose_builtin(node, ms);
	restore_std(ms->bk_fd[0], ms->bk_fd[1]);
	if (ms->is_in_pipe)
		return (free_all_exit(ms), 0);
	else
		return (ms->l_e_s);
}
