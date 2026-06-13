/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   inter.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/30 12:17:36 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/16 16:20:46 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expand.h"

int	ft_check_inter(char c, char *pattern, int *j, t_ms *ms)
{
	char	*inter;
	int		type;
	int		len_inter;
	int		save_j;

	save_j = *j;
	(*j) = (*j) + 1;
	len_inter = ft_len_inter(pattern, *j);
	inter = ft_make_inter(pattern, len_inter, j, ms);
	type = ft_type_inter(inter, len_inter);
	if (type == INTER_INTER)
		return (ft_check_inter_inter(c, inter));
	else if (type == INTER_N_INTER)
		return (ft_check_inter_n_inter(c, inter));
	else if (type == INTER_NORMAL)
		return (ft_check_inter_normal(c, inter));
	else if (type == INTER_N_NORMAL)
		return (ft_check_inter_n_normal(c, inter));
	free(inter);
	*j = save_j;
	return (0);
}

int	ft_check_inter_inter(char c, char *inter)
{
	int	i;

	i = inter[0];
	if (i > inter[2])
		return (0);
	while (i <= inter[2])
	{
		if (c == i)
			return (1);
		i++;
	}
	free(inter);
	return (0);
}

int	ft_check_inter_n_inter(char c, char *inter)
{
	int	i;

	i = inter[1];
	if (i > inter[3])
		return (0);
	while (i <= inter[3])
	{
		if (c == i)
			return (0);
		i++;
	}
	free(inter);
	return (1);
}

int	ft_check_inter_normal(char c, char *inter)
{
	int	i;

	i = 0;
	while (inter[i])
	{
		if (c == inter[i])
			return (1);
		i++;
	}
	free(inter);
	return (0);
}

int	ft_check_inter_n_normal(char c, char *inter)
{
	int	i;

	i = 0;
	while (inter[i])
	{
		if (c == inter[i])
			return (0);
		i++;
	}
	free(inter);
	return (1);
}
