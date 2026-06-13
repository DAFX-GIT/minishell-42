/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_pattern_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 15:25:33 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/16 15:31:57 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expand.h"

t_pattern	ft_setup_pattern(void)
{
	t_pattern	pat;

	pat.i = 0;
	pat.j = 0;
	pat.last_star_i = -1;
	pat.last_star_j = -1;
	pat.type = GENERAL;
	return (pat);
}

int	ft_type_with_esc(char *arg, int j, int type)
{
	if (type == ESCAPE && arg[j] != B_S)
		return (GENERAL);
	else if (arg[j] == B_S && (j == 0 || arg[j - 1] != B_S) && type != SQUOTE)
		return (ESCAPE);
	else if (arg[j] == Q_S && type != DQUOTE)
	{
		if (type == GENERAL)
			return (SQUOTE);
		if (type == SQUOTE)
			return (GENERAL);
	}
	else if (arg[j] == Q_D && type != SQUOTE
		&& (j == 0 || arg[j - 1] != B_S))
	{
		if (type == GENERAL)
			return (DQUOTE);
		if (type == DQUOTE)
			return (GENERAL);
	}
	return (type);
}
