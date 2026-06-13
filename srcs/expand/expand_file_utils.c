/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_file_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 14:38:16 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/17 15:56:58 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expand.h"

void	ft_expand_file_var(char *arg, t_ms *ms, t_list **mid_list)
{
	t_var_param	v_param;
	char		*current;

	v_param.type = GENERAL;
	v_param.i = 0;
	current = ft_strdup_p(arg, ms);
	while (current[v_param.i] && current[v_param.i + 1])
	{
		v_param.type = ft_type_senti(current, v_param.i, v_param.type);
		if (v_param.type != SQUOTE && current[v_param.i] == '$'
			&& (ft_is_correct(current[v_param.i + 1])
				|| current[v_param.i + 1] == '?'))
		{
			current = ft_expand_this_var(current, ms, &v_param);
			if (!current)
				return (ms->l_e_s = 1, free_all_exit(ms));
			continue ;
		}
		v_param.i++;
	}
	ft_lstadd_back(mid_list, ft_lstnew_p(ft_strdup_p(current, ms), ms));
	free(current);
}

void	ft_ambigous_err(t_redir *redir, t_ms *ms)
{
	char	*to_print;

	to_print = ft_strjoin_p(ms->prog_name, ": ", ms);
	to_print = ft_strjoin_ff_p(to_print, redir->file, ms);
	to_print = ft_strjoin_ff_p(to_print, ": ambigous redirect\n", ms);
	write(2, to_print, ft_strlen(to_print));
	free(to_print);
	ms->expand_file_err = 1;
}
