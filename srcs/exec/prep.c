/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prep.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 14:56:15 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/16 17:30:48 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

size_t	list_len(t_envll *envll)
{
	t_envll	*env;
	size_t	i;

	i = 0;
	env = envll;
	while (env != NULL)
	{
		i++;
		env = env->next;
	}
	return (i);
}

char	**prep_envp(t_ms *ms)
{
	char	**envp;
	t_envll	*env;
	char	*cur_key;
	int		i;

	i = 0;
	i = 0;
	envp = malloc(sizeof(char *) * (list_len(ms->envll) + 1));
	if (!envp)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	env = ms->envll;
	while (env != NULL)
	{
		cur_key = ft_strjoin(env->key, "=");
		while (env != NULL && !ft_strncmp(cur_key, env->key,
				ft_strlen(env->key)))
		{
			envp[i] = ft_strjoin_p(cur_key, env->content, ms);
			i++;
			env = env->next;
		}
		free(cur_key);
	}
	envp[i] = NULL;
	return (envp);
}
