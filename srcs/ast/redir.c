/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 12:09:12 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/17 14:19:38 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ast.h"

t_redir	*ft_new_redir(int type, char *file, t_ms *ms)
{
	t_redir	*new_redir;

	new_redir = malloc(sizeof(t_redir));
	if (!new_redir)
		return (NULL);
	if (type == R_HD || type == R_HD_NO)
	{
		new_redir->file = ft_strjoin_fs_p("/tmp/.", ft_ultoa_p((long)ms, ms),
				ms);
		new_redir->file = ft_strjoin_ff_p(new_redir->file, "heredoc_tmp", ms);
		new_redir->file = ft_strjoin_df_p(new_redir->file,
				ft_itoa_p(ms->hd_nb++, ms), ms);
	}
	else
		new_redir->file = ft_strdup(file);
	new_redir->type = type;
	new_redir->next = NULL;
	return (new_redir);
}

void	ft_add_back_redir(t_redir **redir, t_redir *new_redir)
{
	t_redir	*current;

	if (!(*redir))
	{
		*redir = new_redir;
		return ;
	}
	current = *redir;
	while (current->next != NULL)
		current = current->next;
	current->next = new_redir;
}
