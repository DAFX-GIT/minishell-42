/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/30 21:25:30 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 13:36:48 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_builtin(t_ast_node *node, t_ms *ms)
{
	int	i;

	i = -1;
	while (node->args[++i])
	{
		if (!ft_strcmp(node->args[i], "cd"))
			return (EXIT_SUCCESS);
		else if (!ft_strcmp(node->args[i], "echo"))
			return (EXIT_SUCCESS);
		else if (!ft_strcmp(node->args[i], "env"))
			return (EXIT_SUCCESS);
		else if (!ft_strcmp(node->args[i], "exit"))
			return (EXIT_SUCCESS);
		else if (!ft_strcmp(node->args[i], "export"))
			return (EXIT_SUCCESS);
		else if (!ft_strcmp(node->args[i], "pwd"))
			return (EXIT_SUCCESS);
		else if (!ft_strcmp(node->args[i], "unset"))
			return (EXIT_SUCCESS);
		else if (!ft_strcmp(node->args[i], "history"))
			return (EXIT_SUCCESS);
		if (!check_assign(node->args[i], ms))
			break ;
	}
	return (EXIT_FAILURE);
}

void	cpy_env_to_tmp(t_ms *ms)
{
	t_envll	*env;
	t_envll	*tmp;

	env = ms->envll;
	if (!env)
		return ;
	tmp = NULL;
	tmp = new_node(env->content, env->key, env->export, ms);
	if (!tmp)
		return (ms->l_e_s = 1, free_all_exit(ms), (void)0);
	ms->tmp = tmp;
	env = env->next;
	while (env)
	{
		tmp->next = new_node(env->content, env->key, env->export, ms);
		env = env->next;
		tmp = tmp->next;
	}
}

int	assign_tmp(t_ast_node *node, t_ms *ms)
{
	int	i;

	i = 0;
	cpy_env_to_tmp(ms);
	ms->in_tmp_env = 1;
	while (node->args && node->args[i] && check_assign(node->args[i], ms))
	{
		if (!manual_assign(node->args[i], ms))
			break ;
		i++;
	}
	ms->in_tmp_env = 0;
	if (i == 0)
		return (0);
	node->args = trunc_args(node->args, i, ms);
	return (0);
}

int	choose_builtin(t_ast_node *node, t_ms *ms)
{
	int	status;

	status = 0;
	if (check_assign(node->args[0], ms))
		status = assign_tmp(node, ms);
	if (status)
		return (status);
	if (!ft_strcmp(node->args[0], "cd"))
		status = ft_cd(node->args, ms);
	else if (!ft_strcmp(node->args[0], "echo"))
		status = ft_echo(node->args);
	else if (!ft_strcmp(node->args[0], "env"))
		status = ft_env(ms);
	else if (!ft_strcmp(node->args[0], "exit"))
		status = ft_exit(node->args, ms);
	else if (!ft_strcmp(node->args[0], "export"))
		status = ft_export(node->args, ms);
	else if (!ft_strcmp(node->args[0], "pwd"))
		status = ft_pwd(ms);
	else if (!ft_strcmp(node->args[0], "unset"))
		status = ft_unset(node->args, ms);
	else if (!ft_strcmp(node->args[0], "history"))
		status = ft_history(node->args[1], ms);
	return (status);
}
