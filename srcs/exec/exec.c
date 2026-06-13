/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/25 09:32:47 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 13:33:33 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

int	exec_cmd(t_ast_node *node, t_ms *ms)
{
	char	*to_assign;

	ft_expand(node, ms);
	assign(ms, node, NULL);
	if (!node || !node->args || !node->args[0])
	{
		if (node && node->redir)
		{
			ms->l_e_s = redir_bk(node, ms);
			restore_std(ms->bk_fd[0], ms->bk_fd[1]);
		}
		if (ms->is_in_pipe)
			exit(ms->l_e_s);
		return (ms->l_e_s);
	}
	to_assign = ft_strjoin_p("_=", node->args[0], ms);
	(manual_assign(to_assign, ms), free(to_assign));
	if (check_builtin(node, ms) == EXIT_SUCCESS)
		return (exec_builtin(node, ms));
	if (!ms->is_in_pipe)
		return (fork_run_wait(node, ms));
	return (run(node, ms), 1);
}

int	exec_sub(t_ast_node *node, t_ms *ms)
{
	int	id;
	int	status;

	id = fork();
	if (id < 0)
		return (EXIT_FAILURE);
	if (id == 0)
	{
		ms->is_in_pipe = 0;
		if (node->redir && handle_redir(node, ms))
			return (ms->l_e_s = 1, free_all_exit(ms), 1);
		ms->l_e_s = exec(node->left, ms);
		free_all_exit(ms);
	}
	waitpid(id, &status, 0);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (EXIT_FAILURE);
}

void	mario(t_ast_node *node, t_ms *ms, int IO)
{
	ms->is_in_pipe = 1;
	dup2(ms->pipe_fd[IO], IO);
	close(ms->pipe_fd[0]);
	close(ms->pipe_fd[1]);
	exit(exec(node, ms));
}

int	exec_pipe(t_ast_node *left, t_ast_node *right, t_ms *ms)
{
	pid_t	pid_l;
	pid_t	pid_r;
	int		status;

	if (pipe(ms->pipe_fd) == -1)
		return (perror("pipe"), EXIT_FAILURE);
	pid_l = fork();
	if (pid_l == 0)
		mario(left, ms, STDOUT_FILENO);
	pid_r = fork();
	if (pid_r == 0)
		mario(right, ms, STDIN_FILENO);
	close(ms->pipe_fd[0]);
	close(ms->pipe_fd[1]);
	waitpid(pid_l, NULL, 0);
	waitpid(pid_r, &status, 0);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (EXIT_FAILURE);
}

int	exec(t_ast_node *node, t_ms *ms)
{
	int	left_status;

	if (node->type == NODE_CMD)
		return (exec_cmd(node, ms));
	if (node->type == NODE_PAREN)
		return (exec_sub(node, ms));
	if (node->type == NODE_PIPE)
		return (exec_pipe(node->left, node->right, ms));
	left_status = exec(node->left, ms);
	if (node->type == NODE_AND)
	{
		if (left_status == EXIT_SUCCESS)
			return (exec(node->right, ms));
		return (left_status);
	}
	if (node->type == NODE_OR)
	{
		if (left_status != EXIT_SUCCESS)
			return (exec(node->right, ms));
		return (left_status);
	}
	return (1);
}
