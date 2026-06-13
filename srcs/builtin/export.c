/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 15:46:20 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 15:42:28 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	export_all(t_envll *head, t_ms *ms)
{
	char	*to_print;

	while (head)
	{
		if (head->export)
		{
			to_print = ft_strjoin_p("export ", "'", ms);
			to_print = ft_strjoin_ff_p(to_print, head->key, ms);
			to_print = ft_strjoin_ff_p(to_print, "=", ms);
			to_print = ft_strjoin_ff_p(to_print, head->content, ms);
			to_print = ft_strjoin_ff_p(to_print, "'", ms);
			to_print = ft_strjoin_ff_p(to_print, "\n", ms);
			write(STDOUT_FILENO, to_print, ft_strlen(to_print));
			free(to_print);
		}
		head = head->next;
	}
	return (EXIT_SUCCESS);
}

int	set_export(char *str, t_ms *ms)
{
	t_envll	*envll;
	char	*key;
	int		i;

	i = 0;
	envll = ms->envll;
	while (str[i] && str[i] != '+' && str[i] != '=')
		i++;
	key = ft_strndup_p(str, i, ms);
	while (str && envll)
	{
		if (!ft_strcmp(envll->key, key))
		{
			envll->export = 1;
			return (free(key), 0);
		}
		else
			envll = envll->next;
	}
	return (free(key), 1);
}

int	export_tmp_to_env(char **strs, t_ms *ms, int j)
{
	t_envll	*tmp;
	t_envll	*env;

	if (!strs || !strs[j])
		return (0);
	tmp = ms->tmp;
	while (tmp && ft_strcmp(tmp->key, strs[j]))
		tmp = tmp->next;
	if (!tmp)
		return (1);
	env = ms->envll;
	while (env && ft_strcmp(env->key, strs[j]))
		env = env->next;
	if (env)
	{
		free(env->content);
		env->content = ft_strdup_p(tmp->content, ms);
		env->export = 1;
	}
	else
		insert_end(ms, tmp->content, tmp->key, 1);
	set_export(strs[j], ms);
	return (export_tmp_to_env(strs, ms, j + 1));
}

int	ft_export(char **strs, t_ms *ms)
{
	int	j;

	if (!strs[1])
		return (export_all(ms->envll, ms));
	j = 1;
	if (ms->tmp)
		return (export_tmp_to_env(strs, ms, 1));
	while (strs[j])
	{
		if (!is_valid_identifier(strs[j]))
			return (print_err_export(strs[j], ms), 1);
		if (check_assign(strs[j], ms))
			manual_assign(strs[j], ms);
		set_export(strs[j], ms);
		j++;
	}
	return (EXIT_SUCCESS);
}
