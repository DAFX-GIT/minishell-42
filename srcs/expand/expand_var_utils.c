/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_var_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 13:05:40 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/17 13:38:37 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expand.h"

char	*ft_make_new_args(char *arg, char *var_content,
			t_var_param *v_param, t_ms *ms)
{
	char	*new_content;

	ft_non(arg, v_param, ms);
	new_content = ft_strjoin(v_param->before_var, var_content);
	if (!new_content)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	new_content = ft_strjoin_ff(new_content, v_param->after_var);
	if (!new_content)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	free(arg);
	free(v_param->after_var);
	return (new_content);
}

char	*ft_replace_var(char *arg, char *var_content,
			t_var_param *v_param, t_ms *ms)
{
	char	*new_content;

	ft_non(arg, v_param, ms);
	new_content = ft_strjoin(v_param->before_var, var_content);
	if (!new_content)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	new_content = ft_strjoin_ff(new_content, v_param->after_var);
	if (!new_content)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	free(arg);
	free(v_param->after_var);
	return (new_content);
}

char	*ft_suppr_var(char *arg, t_var_param *v_param, t_ms *ms)
{
	char	*new_content;

	ft_non(arg, v_param, ms);
	new_content = ft_strjoin(v_param->before_var, v_param->after_var);
	if (!new_content)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	free(arg);
	free(v_param->after_var);
	return (new_content);
}

void	ft_add_split_word(t_list **mid_list, char *current,
		t_var_split *v_split, t_ms *ms)
{
	char	*word;

	if (v_split->i <= v_split->start)
		return ;
	word = ft_strndup_p(current + v_split->start,
			v_split->i - v_split->start, ms);
	ft_lstadd_back(mid_list, ft_lstnew_p(word, ms));
}
