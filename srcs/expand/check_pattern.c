/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_pattern.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/30 15:37:31 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/17 13:39:13 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expand.h"

int	ft_check_pattern(char *file, char *p, t_pattern pat, t_ms *ms)
{
	while (file[pat.i])
	{
		while (p[pat.j] == Q_S || p[pat.j] == Q_D || p[pat.j] == B_S)
			pat.type = ft_type_with_esc(p, pat.j++, pat.type);
		if (pat.type == GENERAL && pat.type != ESCAPE && p[pat.j] == '*')
			ft_star(&pat, p);
		else if (pat.type == GENERAL && pat.type != ESCAPE && p[pat.j] == '[')
		{
			if (ft_check_inter(file[pat.i], p, &pat.j, ms))
				pat.i++;
			else if (pat.last_star_j == -1)
				return (0);
		}
		else if ((p[pat.j] == '?' && file[pat.i]) || p[pat.j] == file[pat.i])
			ft_classic(&pat);
		else if (pat.last_star_j != -1)
			ft_back_star(&pat);
		else
			return (0);
	}
	while ((pat.type == GENERAL && p[pat.j] == '*')
		|| p[pat.j] == Q_S || p[pat.j] == Q_D)
		pat.type = ft_type_with_esc(p, pat.j++, pat.type);
	return (p[pat.j] == '\0');
}

void	ft_star(t_pattern *pat, char *pattern)
{
	while (pattern[pat->j] == '*')
		pat->j++;
	pat->last_star_j = pat->j;
	pat->last_star_i = pat->i;
	pat->last_type = pat->type;
}

void	ft_classic(t_pattern *pat)
{
	pat->i++;
	pat->j++;
}

void	ft_back_star(t_pattern *pat)
{
	pat->i = ++pat->last_star_i;
	pat->j = pat->last_star_j;
	pat->type = pat->last_type;
}
