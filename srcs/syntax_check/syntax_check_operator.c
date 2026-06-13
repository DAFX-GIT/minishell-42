/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_check_operator.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 12:11:49 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/13 14:36:15 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "syntax_check.h"

int	ft_check_operator(t_token **token, t_ms *ms)
{
	if (!ft_check_pipe(token))
		return (ft_syntax_error("|", ms));
	else if (!ft_check_or(token))
		return (ft_syntax_error("||", ms));
	else if (!ft_check_and(token))
		return (ft_syntax_error("&&", ms));
	return (1);
}

int	ft_check_pipe(t_token **token)
{
	int	i;

	i = 1;
	if (token[0] && token[0]->type == PIPE)
		return (0);
	while (token[i])
	{
		if ((ft_type_operator(token[i - 1]) || ft_type_redir(token[i - 1])) \
		&& token[i]->type == PIPE)
			return (0);
		i++;
	}
	if (token[i - 1]->type == PIPE)
		return (0);
	return (1);
}

int	ft_check_or(t_token **token)
{
	int	i;

	i = 1;
	if (token[0] && token[0]->type == OR)
		return (0);
	while (token[i])
	{
		if ((ft_type_operator(token[i - 1]) || ft_type_redir(token[i - 1])) \
		&& token[i]->type == OR)
			return (0);
		i++;
	}
	if (token[i - 1]->type == OR)
		return (0);
	return (1);
}

int	ft_check_and(t_token **token)
{
	int	i;

	i = 1;
	if (token[0] && token[0]->type == AND)
		return (0);
	while (token[i])
	{
		if ((ft_type_operator(token[i - 1]) || ft_type_redir(token[i - 1])) \
		&& token[i]->type == AND)
			return (0);
		i++;
	}
	if (token[i - 1]->type == AND)
		return (0);
	return (1);
}
