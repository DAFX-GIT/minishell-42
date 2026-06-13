/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_heredoc_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 20:34:58 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/17 13:38:23 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expand.h"

void	ft_search_var_heredoc(char **mots, t_ms *ms, t_hd_param *hd_param,
		char *var)
{
	t_envll	*current;

	current = ms->envll;
	while (current != NULL)
	{
		if (!ft_strcmp(var, current->key))
		{
			ft_replace_var_heredoc(mots, hd_param, current, ms);
			return ;
		}
		current = current->next;
	}
	ft_suppr_var_heredoc(mots, hd_param, ms);
}

void	ft_replace_var_heredoc(char **mots, t_hd_param *hd_param,
		t_envll *current, t_ms *ms)
{
	char	*new_str;
	char	*new_complete_str;

	new_str = ft_strdup_p(current->content, ms);
	ft_oui_heredoc(mots, hd_param, ms);
	new_complete_str = ft_strjoin_ff_p(hd_param->before_hd, new_str, ms);
	new_complete_str = ft_strjoin_ff_p(new_complete_str,
			hd_param->after_hd, ms);
	free(mots[hd_param->i]);
	mots[hd_param->i] = new_complete_str;
	free(hd_param->after_hd);
	free(new_str);
}

void	ft_suppr_var_heredoc(char **mots, t_hd_param *hd_param, t_ms *ms)
{
	char	*new_arg;

	ft_oui_heredoc(mots, hd_param, ms);
	new_arg = ft_strjoin_ff_p(hd_param->before_hd, hd_param->after_hd, ms);
	free(mots[hd_param->i]);
	mots[hd_param->i] = new_arg;
	free(hd_param->after_hd);
}

void	ft_oui_heredoc(char **mots, t_hd_param *hd_param, t_ms *ms)
{
	int	index;
	int	ind;

	ind = 0;
	hd_param->before_hd = malloc(hd_param->j + 1);
	if (!hd_param->before_hd)
		return (ms->l_e_s = 1, free_all_exit(ms));
	index = -1;
	while (++index < hd_param->j - 1)
		hd_param->before_hd[index] = mots[hd_param->i][index];
	hd_param->before_hd[index] = '\0';
	index += hd_param->len_hd + 1;
	hd_param->after_hd = malloc(ft_strlen(mots[hd_param->i]) - index + 1);
	if (!hd_param->after_hd)
		return (ms->l_e_s = 1, free_all_exit(ms));
	while (mots[hd_param->i][index] != '\0')
	{
		hd_param->after_hd[ind] = mots[hd_param->i][index];
		index++;
		ind++;
	}
	hd_param->after_hd[ind] = '\0';
}

char	**ft_found_heredoc(char *file, t_ms *ms)
{
	int		fd;
	int		i;
	char	*mot;
	char	**mots;

	mots = malloc(sizeof(char *) * (ft_len_file(file) + 1));
	if (!mots)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	fd = open(file, O_RDONLY);
	if (fd < 0)
		return (NULL);
	if (!mots)
		return (NULL);
	i = 0;
	mot = get_next_line(fd);
	while (mot)
	{
		mots[i] = ft_strndup_p(mot, ft_strlen(mot) - 1, ms);
		free(mot);
		mot = get_next_line(fd);
		i++;
	}
	return (mots[i] = NULL, close(fd), mots);
}
