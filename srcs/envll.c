/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   envll.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 19:22:20 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/16 18:22:39 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_strlen_stop(char *str, char STOP)
{
	int	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i] && str[i] != STOP)
		i++;
	if (str[i] == STOP)
		i++;
	return (i);
}

t_envll	*new_node(char *item, char *key, int export, t_ms *ms)
{
	t_envll	*node;

	node = malloc(sizeof(t_envll));
	if (!node)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	node->content = ft_strdup_p(item, ms);
	node->key = ft_strdup_p(key, ms);
	node->export = export;
	node->next = NULL;
	return (node);
}

t_envll	*insert_end(t_ms *ms, char *item, char *key, int export)
{
	t_envll	*last;
	t_envll	*temp;

	temp = new_node(item, key, export, ms);
	if (ms->envll == NULL)
	{
		ms->envll = temp;
		return (temp);
	}
	last = ms->envll;
	while (last->next != NULL)
	{
		last = last->next;
	}
	last->next = temp;
	return (ms->envll);
}

t_envll	*get_envll(char **envp, t_ms *ms)
{
	int		i;
	int		n;
	char	*key;
	t_envll	*root;

	i = 0;
	n = 0;
	root = NULL;
	while (envp[i])
	{
		n = ft_strlen_stop(envp[i], '=');
		key = ft_strndup_p(envp[i], n - 1, ms);
		root = insert_end(ms, envp[i] + n, key, 1);
		free(key);
		i++;
	}
	return (root);
}

void	ft_free_env(t_envll *env)
{
	t_envll	*current;
	t_envll	*temp;

	current = env;
	while (current)
	{
		temp = current->next;
		if (current->key)
			free(current->key);
		if (current->content)
			free(current->content);
		if (current)
			free(current);
		current = temp;
	}
}
