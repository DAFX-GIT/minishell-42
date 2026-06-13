/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   assignement.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/07 12:46:45 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/16 17:16:02 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "assignement.h"

int	manual_assign(char *to_assign, t_ms *ms)
{
	char	*key;
	int		i;

	i = 0;
	i = 0;
	while (to_assign[i] && to_assign[i] != '+' && to_assign[i] != '=')
		i++;
	if (!to_assign[i])
		return (0);
	key = ft_strndup_p(to_assign, i, ms);
	if (!ft_strisalnum(key))
	{
		free(key);
		return (0);
	}
	add_content(to_assign, ms, key, i);
	return (1);
}

int	check_assign(char *str, t_ms *ms)
{
	int		i;
	char	*key;

	i = 0;
	while (str[i] && str[i] != '+' && str[i] != '=')
		i++;
	if (!str[i])
		return (0);
	key = ft_strndup_p(str, i, ms);
	if (!ft_strisalnum(key))
	{
		free(key);
		return (0);
	}
	free(key);
	return (1);
}

int	only_assign(char **args, t_ms *ms)
{
	int	i;

	i = 0;
	while (args[i])
		if (!check_assign(args[i++], ms))
			return (0);
	return (1);
}

void	assign_to_env(t_ast_node *node, t_ms *ms)
{
	int	i;

	i = 0;
	while (node->args && node->args[i] && check_assign(node->args[i], ms))
	{
		if (!manual_assign(node->args[i], ms))
			break ;
		i++;
	}
	if (i == 0)
		return ;
	node->args = trunc_args(node->args, i, ms);
}

void	assign(t_ms *ms, t_ast_node *node, char *to_assign)
{
	if (to_assign)
	{
		manual_assign(to_assign, ms);
		return ;
	}
	else if (only_assign(node->args, ms) || ms->is_in_fork)
		return (assign_to_env(node, ms));
	return ;
}
