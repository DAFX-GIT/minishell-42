/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell_gnl_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adastugu <adastugu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 18:32:52 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 14:39:12 by adastugu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "shell_gnl.h"

char	*clean(char *str, t_ms *ms, int state)
{
	char	*new;
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	while (str[i] && !(state == GENERAL && (str[i] == '\n' || str[i] == ';')))
		cc_ls(str[i++], &state);
	if (str[i] == '\n' || str[i] == ';')
		i++;
	while (str[i + j])
		j++;
	if (j == 0)
		return (free(str), new = malloc(1), new[0] = 0, new);
	new = malloc(j + 1);
	if (!new)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	j = 0;
	while (str[i + j])
	{
		new[j] = str[i + j];
		j++;
	}
	return (new[j] = 0, free(str), new);
}

char	*extract(char *str, t_ms *ms, int state)
{
	char	*res;
	size_t	i;

	i = 0;
	while (str[i] && !(state == GENERAL && (str[i] == '\n' || str[i] == ';')))
		cc_ls(str[i++], &state);
	if (i == 0)
		return (NULL);
	if (str[i] == ';')
		i++;
	res = malloc(i + 1);
	if (!res)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	i = 0;
	state = GENERAL;
	while (str[i] && !(state == GENERAL && (str[i] == '\n' || str[i] == ';')))
	{
		res[i] = str[i];
		cc_ls(str[i++], &state);
	}
	if (str[i] == ';')
		res[i] = str[i];
	if (str[i] == ';')
		i++;
	return (res[i] = 0, res);
}

void	soft_exit(t_ms *ms)
{
	if (ms->input)
	{
		free(ms->input);
		ms->input = NULL;
	}
	if (ms->line)
	{
		free(ms->line);
		ms->line = NULL;
	}
	if (ms->cmd)
	{
		free(ms->cmd);
		ms->cmd = NULL;
	}
}

char	*gnl_strip_n(int fd)
{
	char	*res;

	res = get_next_line(fd);
	if (res && check_nl(res))
		res[ft_strlen(res) - 1] = '\0';
	return (res);
}
