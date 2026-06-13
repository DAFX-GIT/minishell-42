/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 18:10:06 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 14:19:51 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

int	test_access(char *tmp, int *status)
{
	if (access(tmp, F_OK) == 0)
	{
		if (check_exec(tmp) != EXIT_SUCCESS)
		{
			*status = 126;
			free(tmp);
			tmp = NULL;
			return (0);
		}
		else
			return (1);
	}
	else
	{
		free(tmp);
		tmp = NULL;
		return (0);
	}
}

char	*search_path(char *cmd, t_ms *ms, int *status)
{
	char	*tmp;
	t_envll	*env;
	char	**path;
	int		i;

	env = ms->envll;
	if (!cmd[1])
		return (*status = 127, NULL);
	tmp = ft_strjoin_ff_p(ft_get_pwd(ms), cmd, ms);
	if (test_access(tmp, status))
		return (tmp);
	while (ft_strncmp(env->key, "PATH", ft_strlen(env->key)) && env->next)
		env = env->next;
	path = ft_split_p(env->content, ':', ms);
	i = 0;
	while (path[i])
	{
		tmp = ft_strjoin_p(path[i], cmd, ms);
		if (test_access(tmp, status))
			return (free_path(path), tmp);
		i++;
	}
	if (*status == 126)
		return (free_path(path), NULL);
	return (*status = 127, free_path(path), NULL);
}

void	print_path_err(t_ast_node *node, t_ms *ms)
{
	char	*to_print;

	to_print = ft_strjoin_p(ms->prog_name, ": ", ms);
	if (ms->non_interactive)
	{
		to_print = ft_strjoin_ff_p(to_print, "line ", ms);
		to_print = ft_strjoin_df_p(to_print, ft_itoa_p(ms->cmd_nb, ms), ms);
		to_print = ft_strjoin_ff_p(to_print, ": ", ms);
	}
	to_print = ft_strjoin_ff_p(to_print, node->args[0], ms);
	to_print = ft_strjoin_ff_p(to_print, ": command not found\n", ms);
	write(2, to_print, ft_strlen(to_print));
	free(to_print);
	ms->l_e_s = 127;
	free_all_exit(ms);
}

void	print_path_err_126(t_ast_node *node, t_ms *ms)
{
	char	*to_print;

	to_print = ft_strjoin_p(ms->prog_name, ": ", ms);
	if (ms->non_interactive)
	{
		to_print = ft_strjoin_ff_p(to_print, "line ", ms);
		to_print = ft_strjoin_df_p(to_print, ft_itoa_p(ms->cmd_nb, ms), ms);
		to_print = ft_strjoin_ff_p(to_print, ": ", ms);
	}
	to_print = ft_strjoin_ff_p(to_print, node->args[0], ms);
	to_print = ft_strjoin_ff_p(to_print, ": Permission denied\n", ms);
	write(2, to_print, ft_strlen(to_print));
	free(to_print);
	ms->l_e_s = 126;
	free_all_exit(ms);
}

char	*prep_path(t_ast_node *node, t_ms *ms, int *status)
{
	char	*cmd;
	char	*cmd_path;

	cmd = ft_strjoin_p("/", node->args[0], ms);
	cmd_path = search_path(cmd, ms, status);
	free(cmd);
	if ((!cmd_path || (!node->args[0][0] && !node->redir)) && *status == 127)
		return (print_path_err(node, ms), NULL);
	if (!cmd_path && *status == 126)
		return (print_path_err_126(node, ms), NULL);
	return (cmd_path);
}
