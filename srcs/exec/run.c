/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   run.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adastugu <adastugu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 17:46:25 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 16:15:25 by adastugu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

void	print_point_err(t_ast_node *node, t_ms *ms)
{
	char	*to_print;

	(void)node;
	to_print = ft_strjoin_p(ms->prog_name,
			": .: filename argument required\n.: usage: . filename [arguments]\n",
			ms);
	write(2, to_print, ft_strlen(to_print));
	free(to_print);
	ms->l_e_s = 2;
	free_all_exit(ms);
}

void	print_dpoint_err(t_ast_node *node, t_ms *ms)
{
	char	*to_print;

	(void)node;
	to_print = ft_strjoin_p(ms->prog_name, ": ..: command not found\n", ms);
	write(2, to_print, ft_strlen(to_print));
	free(to_print);
}

void	run(t_ast_node *node, t_ms *ms)
{
	int	status;

	status = 0;
	assign(ms, node, NULL);
	if ((!node || !node->args) && node->redir)
		return (ms->l_e_s = 1, free_all_exit(ms));
	if (node->redir)
		if (handle_redir(node, ms))
			return (ms->l_e_s = 1, free_all_exit(ms), (void)0);
	ms->envp = prep_envp(ms);
	check_if_dir(node, ms);
	if (node->args[0][0] == '.' && !node->args[0][1])
		print_point_err(node, ms);
	if (node->args[0][0] == '.' && node->args[0][1] == '.' && !node->args[0][2])
		print_dpoint_err(node, ms);
	if (ft_strchr(node->args[0], '/'))
		ms->path = check_given_path(node, ms, &status);
	else
		ms->path = prep_path(node, ms, &status);
	signal(SIGQUIT, SIG_DFL);
	execve(ms->path, node->args, ms->envp);
	ms->l_e_s = 127;
	free_all_exit(ms);
}

int	fork_run_wait(t_ast_node *node, t_ms *ms)
{
	pid_t	id;
	int		status;

	id = fork();
	if (id == 0)
		return (ms->is_in_fork = 1, (run(node, ms)), 1);
	signal(SIGINT, SIG_IGN);
	waitpid(id, &status, 0);
	init_signal();
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
		write(1, "\n", 1);
	if (WIFEXITED(status))
		ms->l_e_s = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
		ms->l_e_s = child_sig_handle(WTERMSIG(status));
	return (ms->l_e_s);
}
