/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_inter.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/30 15:38:28 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/16 16:40:30 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expand.h"

char	*ft_make_inter(char *pattern, int len_inter, int *j, t_ms *ms)
{
	int		i;
	char	*inter;

	i = 0;
	inter = malloc(len_inter + 1);
	if (!inter)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	while (pattern[*j] && pattern[*j] != ']')
	{
		inter[i] = pattern[*j];
		(*j) = (*j) + 1;
		i++;
	}
	(*j) = (*j) + 1;
	inter[i] = '\0';
	return (inter);
}

int	ft_type_inter(char *inter, int len_inter)
{
	if (inter[0] == '!')
	{
		if (len_inter == 4 && inter[2] == '-')
			return (INTER_N_INTER);
		else
			return (INTER_N_NORMAL);
	}
	else
	{
		if (len_inter == 3 && inter[1] == '-')
			return (INTER_INTER);
		else
			return (INTER_NORMAL);
	}
	return (0);
}

int	ft_len_inter(char *pattern, int j)
{
	int	nb;

	nb = 0;
	while (pattern[j] && pattern[j] != ']')
	{
		nb++;
		j++;
	}
	return (nb);
}
