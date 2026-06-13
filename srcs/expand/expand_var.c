/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_var.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 12:59:42 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/17 13:42:29 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expand.h"

void	ft_expand_var(char *arg, t_ms *ms, t_list **mid_list)
{
	t_var_param	v_param;
	char		*current;

	v_param.type = GENERAL;
	v_param.i = 0;
	current = ft_strdup_p(arg, ms);
	while (current[v_param.i] && current[v_param.i + 1])
	{
		v_param.type = ft_type_senti(current, v_param.i, v_param.type);
		if (v_param.type != SQUOTE && current[v_param.i] == '$'
			&& (ft_is_correct(current[v_param.i + 1])
				|| current[v_param.i + 1] == '?'))
		{
			current = ft_expand_this_var(current, ms, &v_param);
			continue ;
		}
		v_param.i++;
	}
	ft_maybe_split(&v_param, mid_list, current, ms);
}

void	ft_split_expanded_word(t_list **mid_list, char *current, t_ms *ms)
{
	t_var_split	v_split;

	v_split.start = -1;
	v_split.type = GENERAL;
	v_split.i = 0;
	while (current[v_split.i])
	{
		v_split.type = ft_type_senti(current, v_split.i, v_split.type);
		if (v_split.type == GENERAL && ft_is_whitespace(current[v_split.i])
			&& (v_split.i == 0 || current[v_split.i - 1] != B_S))
		{
			if (v_split.start != -1)
			{
				ft_add_split_word(mid_list, current, &v_split, ms);
				v_split.start = -1;
			}
		}
		else if (v_split.start == -1)
			v_split.start = v_split.i;
		v_split.i++;
	}
	if (v_split.start != -1)
		ft_add_split_word(mid_list, current, &v_split, ms);
}

void	ft_maybe_split(t_var_param *v_param, t_list **mid_list,
			char *current, t_ms *ms)
{
	(void)v_param;
	ft_split_expanded_word(mid_list, current, ms);
	free(current);
}

char	*ft_expand_this_var(char *arg, t_ms *ms, t_var_param *v_param)
{
	int	j;

	v_param->i++;
	j = 0;
	v_param->len_var = ft_len_var(arg, v_param->i);
	v_param->var = malloc(v_param->len_var + 1);
	if (!v_param->var)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	while (j < v_param->len_var)
	{
		v_param->var[j] = arg[v_param->i + j];
		j++;
	}
	v_param->var[j] = '\0';
	arg = ft_search_var(arg, ms, v_param);
	v_param->i = ft_strlen(v_param->before_var);
	free(v_param->before_var);
	free(v_param->var);
	return (arg);
}

char	*ft_search_var(char *arg, t_ms *ms, t_var_param *v_param)
{
	t_envll	*current;

	current = ms->envll;
	while (current)
	{
		if (!ft_strcmp(v_param->var, current->key))
		{
			if (v_param->type == GENERAL)
				return (ft_make_new_args(arg, current->content, v_param, ms));
			else
				return (ft_replace_var(arg, current->content, v_param, ms));
			return (arg);
		}
		current = current->next;
	}
	return (ft_suppr_var(arg, v_param, ms));
}
