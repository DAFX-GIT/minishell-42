/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sentinel.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 13:06:44 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/16 16:40:30 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expand.h"

char	*ft_quote_to_sentinel(char *s, t_ms *ms)
{
	t_var_senti	senti;

	senti.i = 0;
	senti.j = 0;
	senti.type = GENERAL;
	senti.res = malloc(ft_strlen(s) * 2 + 1);
	if (!senti.res)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	while (s[senti.i])
	{
		if (s[senti.i] == '\\' && senti.type != SQUOTE)
			ft_backslash_sentinel(s, &senti);
		else if (s[senti.i] == '\'' && senti.type != DQUOTE)
			ft_squote_sentinel(&senti);
		else if (s[senti.i] == '"' && senti.type != SQUOTE)
			ft_dquote_sentinel(&senti);
		else
			senti.res[senti.j++] = s[senti.i++];
	}
	senti.res[senti.j] = '\0';
	return (senti.res);
}

void	ft_backslash_sentinel(char *s, t_var_senti *senti)
{
	if (senti->type == GENERAL || (senti->type == DQUOTE
			&& (s[senti->i + 1] == '\\' || s[senti->i + 1] == '"'
				|| s[senti->i + 1] == '$')))
	{
		senti->i++;
		senti->res[senti->j++] = B_S;
		if (s[senti->i])
			senti->res[senti->j++] = s[senti->i++];
	}
	else
		senti->res[senti->j++] = s[senti->i++];
}

void	ft_squote_sentinel(t_var_senti *senti)
{
	if (senti->type == GENERAL)
		senti->type = SQUOTE;
	else
		senti->type = GENERAL;
	senti->res[senti->j++] = Q_S;
	senti->i++;
}

void	ft_dquote_sentinel(t_var_senti *senti)
{
	if (senti->type == GENERAL)
		senti->type = DQUOTE;
	else
		senti->type = GENERAL;
	senti->res[senti->j++] = Q_D;
	senti->i++;
}

char	*ft_remove_sentinels(char *s, t_ms *ms)
{
	int		i;
	int		j;
	char	*res;

	i = 0;
	j = 0;
	res = malloc(ft_strlen(s) + 1);
	if (!res)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	while (s[i])
	{
		if (s[i] == B_S)
		{
			i++;
			res[j++] = s[i++];
			continue ;
		}
		if (s[i] != Q_S && s[i] != Q_D)
			res[j++] = s[i];
		i++;
	}
	res[j] = '\0';
	return (res);
}
