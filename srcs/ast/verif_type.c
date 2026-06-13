/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   verif_type.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adastugu <adastugu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 12:12:48 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/11 18:40:29 by adastugu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ast.h"

int	ft_type_redir(t_token *token)
{
	if (token->type == R_APPEND || token->type == R_HD || token->type == R_IN
		|| token->type == R_OUT || token->type == R_HD_NO)
		return (1);
	return (0);
}

int	ft_type_operator(t_token *token)
{
	if (token->type == PIPE || token->type == AND || token->type == OR)
		return (1);
	return (0);
}

int	ft_choose_type(int type)
{
	if (type == PIPE)
		return (NODE_PIPE);
	else if (type == AND)
		return (NODE_AND);
	else if (type == OR)
		return (NODE_OR);
	return (1);
}

int	ft_as_redir(t_token **token, int i)
{
	while (token[i] && (token[i]->type == WORD || ft_type_redir(token[i])))
	{
		if (ft_type_redir(token[i]))
			return (1);
		i++;
	}
	return (0);
}
