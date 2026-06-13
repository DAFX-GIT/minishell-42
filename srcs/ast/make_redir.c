/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   make_redir.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adastugu <adastugu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 12:12:06 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/09 15:10:01 by adastugu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ast.h"

void	ft_make_redir(t_token **token, int i, t_redir **redir, t_ms *ms)
{
	while (token[i] && (ft_type_redir(token[i]) || token[i]->type == WORD))
	{
		if (ft_type_redir(token[i]))
		{
			ft_add_back_redir(redir, ft_new_redir(token[i]->type, token[i
					+ 1]->content, ms));
			i++;
		}
		i++;
	}
}

int	ft_make_redir_subshell(t_token **token, int i, t_redir **redir, t_ms *ms)
{
	int	nb;

	nb = 0;
	while (token[i] && (ft_type_redir(token[i])))
	{
		if (ft_type_redir(token[i]))
		{
			ft_add_back_redir(redir, ft_new_redir(token[i]->type, token[i
					+ 1]->content, ms));
			i++;
			nb += 2;
		}
		i++;
	}
	return (nb);
}
