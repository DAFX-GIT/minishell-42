/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_expand.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 22:32:02 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/16 17:49:19 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heredoc.h"

void	ft_strip_quotes_backslash(char *delimiter)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (delimiter[i])
	{
		if (delimiter[i] == '\\')
		{
			i++;
			if (delimiter[i])
				delimiter[j++] = delimiter[i++];
			continue ;
		}
		if (delimiter[i] == '\'' || delimiter[i] == '"')
		{
			i++;
			continue ;
		}
		delimiter[j++] = delimiter[i++];
	}
	delimiter[j] = '\0';
}

void	ft_clean_delimiter(char *delimiter, t_ms *ms)
{
	ft_del_the_cringe_dollar_hd(delimiter, ms);
	ft_strip_quotes_backslash(delimiter);
}

void	ft_del_the_cringe_dollar_hd(char *args, t_ms *ms)
{
	int		i;
	char	*start;
	char	*end;

	i = 1;
	while (args[i])
	{
		if (args[i - 1] == '$' && (args[i] == '\'' || args[i] == '\"'))
		{
			start = ft_strndup_p(args, i - 1, ms);
			end = ft_strdup_p(args + i, ms);
			free(args);
			args = ft_strjoin_p(start, end, ms);
			free(start);
			free(end);
		}
		i++;
	}
}
