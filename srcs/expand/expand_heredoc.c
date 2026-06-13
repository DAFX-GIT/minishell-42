/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_heredoc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 15:17:04 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/16 16:40:30 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expand.h"

void	ft_expand_heredoc(char *file, t_ms *ms)
{
	char	**mots;

	mots = ft_found_heredoc(file, ms);
	if (!mots)
		return (ms->l_e_s = 1, free_all_exit(ms));
	ft_expand_var_heredoc(mots, ms);
	ft_change_heredoc(mots, file);
	ft_free_tab(mots);
}

void	ft_expand_var_heredoc(char **mots, t_ms *ms)
{
	int	i;

	i = 0;
	while (mots && mots[i])
	{
		if (ft_as_var_arg(mots[i]))
			ft_expand_var_arg_heredoc(mots, i, ms);
		i++;
	}
}

void	ft_change_heredoc(char **mots, char *file)
{
	int	fd;
	int	i;

	fd = open(file, O_WRONLY | O_TRUNC);
	if (fd < 0)
		return ;
	i = 0;
	while (mots[i])
	{
		if (mots)
			ft_putendl_fd(mots[i], fd);
		i++;
	}
	close(fd);
	return ;
}

void	ft_expand_var_arg_heredoc(char **mots, int i, t_ms *ms)
{
	t_hd_param	hd_param;

	hd_param.j = 0;
	hd_param.i = i;
	while (mots[hd_param.i][hd_param.j] && mots[hd_param.i][hd_param.j + 1])
	{
		if (mots[hd_param.i][hd_param.j] == '$'
			&& (ft_is_correct(mots[hd_param.i][hd_param.j + 1])
				|| mots[hd_param.i][hd_param.j + 1] == '?'))
		{
			ft_do_var_heredoc(mots, ms, &hd_param);
			hd_param.j = -1;
		}
		hd_param.j++;
	}
}

void	ft_do_var_heredoc(char **mots, t_ms *ms, t_hd_param *hd_param)
{
	char	*var;
	int		k;

	hd_param->j++;
	hd_param->len_hd = ft_len_var(mots[hd_param->i], hd_param->j);
	var = malloc(hd_param->len_hd + 1);
	if (!var)
		return (ms->l_e_s = 1, free_all_exit(ms));
	k = 0;
	while (k < hd_param->len_hd)
	{
		var[k] = mots[hd_param->i][hd_param->j + k];
		k++;
	}
	var[k] = '\0';
	ft_search_var_heredoc(mots, ms, hd_param, var);
	free(var);
}
