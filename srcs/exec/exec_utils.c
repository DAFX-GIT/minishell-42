/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 17:44:21 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/16 17:27:32 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

void	print_error(t_ast_node *node, t_ms *ms, int err, int status)
{
	char	*to_print;

	errno = err;
	to_print = ft_strjoin_p(ms->prog_name, ": ", ms);
	to_print = ft_strjoin_ff_p(to_print, node->args[0], ms);
	perror(to_print);
	free(to_print);
	ms->l_e_s = status;
	free_all_exit(ms);
}

char	*check_given_path(t_ast_node *node, t_ms *ms, int *status)
{
	struct stat	st;

	*status = 0;
	if (access(node->args[0], F_OK) == 0)
	{
		if (access(node->args[0], X_OK) == -1)
			print_error(node, ms, 13, 126);
		else
		{
			stat(node->args[0], &st);
			if (S_ISDIR(st.st_mode))
				print_error(node, ms, 21, 126);
			else
				return (ft_strdup_p(node->args[0], ms));
		}
	}
	else
		print_error(node, ms, 2, 127);
	return (NULL);
}

void	check_if_dir(t_ast_node *node, t_ms *ms)
{
	struct stat	st;

	if (node->args[0][ft_strlen(node->args[0]) - 1] == '/')
	{
		stat(node->args[0], &st);
		if (S_ISDIR(st.st_mode))
			print_error(node, ms, 21, 126);
		else
			print_error(node, ms, 20, 126);
	}
}
