/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adastugu <adastugu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 17:05:42 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/12 17:05:42 by adastugu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "assignement.h"

char	**trunc_args(char **args, int i, t_ms *ms)
{
	int		j;
	int		size;
	char	**new;

	j = 0;
	while (args && args[j])
		j++;
	size = j - i;
	if (size <= 0)
		ft_free_tab(args);
	if (size <= 0)
		return (NULL);
	new = malloc(sizeof(char *) * (size + 1));
	if (!new)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	j = 0;
	while (args[i])
	{
		new[j++] = ft_strdup_p(args[i++], ms);
	}
	return (new[j] = NULL, ft_free_tab(args), new);
}

int	create_var(char *str, t_ms *ms, char *key, int i)
{
	t_envll	*env;
	t_envll	*new;

	if (ms->in_tmp_env)
		env = ms->tmp;
	else
		env = ms->envll;
	if (str[i] == '=')
		i++;
	while (env->next)
		env = env->next;
	new = malloc(sizeof(t_envll));
	if (!new)
		return (ms->l_e_s = 1, free_all_exit(ms), EXIT_FAILURE);
	new->key = ft_strdup_p(key, ms);
	free(key);
	new->content = ft_strdup_p(str + i, ms);
	new->export = 0;
	new->next = NULL;
	env->next = new;
	return (EXIT_SUCCESS);
}

int	add_content(char *str, t_ms *ms, char *key, int i)
{
	t_envll	*env;

	if (ms->in_tmp_env)
		env = ms->tmp;
	else
		env = ms->envll;
	{
		while (env)
		{
			if (!ft_strcmp(key, env->key))
			{
				if (str[i] == '+')
					return (free(key),
						(env->content = ft_strjoin_ff_p(env->content, str + i
								+ 2, ms)), EXIT_SUCCESS);
				else
					return (free(key), free(env->content),
						env->content = ft_strdup_p(str + i + 1, ms),
						EXIT_SUCCESS);
			}
			env = env->next;
		}
	}
	return (create_var(str, ms, key, i));
}
