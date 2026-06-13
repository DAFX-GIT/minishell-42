/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 14:55:54 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/14 20:28:52 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expand.h"

int	ft_is_assignement(char *arg)
{
	int	i;

	i = 1;
	while (arg[i])
	{
		if (arg[i - 1] && arg[i] && ft_is_correct(arg[i - 1]) && arg[i] == '=')
		{
			while (arg[i] == '=')
				i++;
			if (ft_is_correct(arg[i]))
				return (1);
			else
				return (0);
		}
		i++;
	}
	return (0);
}

int	ft_is_correct(char c)
{
	if (ft_isalnum(c) || c == '_')
		return (1);
	return (0);
}

int	ft_is_wildcard(char c)
{
	if (c == '*' || c == '?' || c == '[')
		return (1);
	return (0);
}

int	ft_len_var(char *var, int j)
{
	int	i;

	i = 0;
	if (var[j] == '?')
		return (1);
	while (var[j + i] && ft_is_correct(var[j + i]))
		i++;
	return (i);
}

int	ft_as_var_arg(char *args)
{
	int	i;

	i = 0;
	while (args[i])
	{
		if (args[i] == '$')
			return (1);
		i++;
	}
	return (0);
}
