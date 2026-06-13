/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils_2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 14:55:45 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/16 16:40:30 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expand.h"

int	ft_as_var_to_exp(char *arg)
{
	int	type;
	int	i;

	type = GENERAL;
	i = 0;
	while (arg[i] && arg[i + 1])
	{
		type = ft_type_senti(arg, i, type);
		if (arg[i] == B_S)
			i++;
		else if (type != SQUOTE && arg[i] == '$'
			&& (ft_is_correct(arg[i + 1]) || arg[i + 1] == '?'))
			return (1);
		i++;
	}
	return (0);
}

int	ft_as_wild_to_exp(char *arg)
{
	int	type;
	int	i;

	type = GENERAL;
	i = 0;
	while (arg[i])
	{
		type = ft_type_senti(arg, i, type);
		if (type == GENERAL && ft_is_wildcard(arg[i]))
			return (1);
		i++;
	}
	return (0);
}

int	ft_type_senti(char *args, int j, int type)
{
	if (args[j] == Q_S && type != DQUOTE)
	{
		if (type == GENERAL)
			return (SQUOTE);
		if (type == SQUOTE)
			return (GENERAL);
	}
	else if (args[j] == Q_D && type != SQUOTE
		&& (j == 0 || args[j - 1] != B_S))
	{
		if (type == GENERAL)
			return (DQUOTE);
		if (type == DQUOTE)
			return (GENERAL);
	}
	return (type);
}

int	ft_type(char *args, int j, int type)
{
	if (args[j] == '\'' && type != DQUOTE)
	{
		if (type == GENERAL)
			return (SQUOTE);
		if (type == SQUOTE)
			return (GENERAL);
	}
	else if (args[j] == '\"' && type != SQUOTE
		&& (j == 0 || args[j - 1] != '\\'))
	{
		if (type == GENERAL)
			return (DQUOTE);
		if (type == DQUOTE)
			return (GENERAL);
	}
	return (type);
}

void	ft_non(char *arg, t_var_param *v_param, t_ms *ms)
{
	int	index;
	int	ind;

	index = 0;
	ind = 0;
	v_param->before_var = malloc(v_param->i);
	if (!v_param->before_var)
		return (ms->l_e_s = 1, free_all_exit(ms));
	while (index < v_param->i - 1)
	{
		v_param->before_var[index] = arg[index];
		index++;
	}
	v_param->before_var[index] = '\0';
	index += v_param->len_var + 1;
	v_param->after_var = malloc(ft_strlen(arg) - index + 1);
	if (!v_param->after_var)
		return (ms->l_e_s = 1, free_all_exit(ms));
	while (arg[index] != '\0')
	{
		v_param->after_var[ind] = arg[index];
		index++;
		ind++;
	}
	v_param->after_var[ind] = '\0';
}
