/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_check_redir.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 12:12:47 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/17 13:47:36 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "syntax_check.h"

int	ft_check_redir(t_token **token, t_ms *ms)
{
	if (ft_check_redir_dup(token) || ft_what_after_redir(token))
	{
		if (token[ft_check_redir_dup(token)]->type == R_OUT)
			return (ft_syntax_error(">", ms));
		else if (token[ft_check_redir_dup(token)]->type == R_IN)
			return (ft_syntax_error("<", ms));
		else if (token[ft_check_redir_dup(token)]->type == R_APPEND)
			return (ft_syntax_error(">>", ms));
		else if (token[ft_check_redir_dup(token)]->type == R_HD)
			return (ft_syntax_error("<<", ms));
		else if (token[ft_what_after_redir(token)]->type == AND)
			return (ft_syntax_error("&&", ms));
		else if (token[ft_what_after_redir(token)]->type == OR)
			return (ft_syntax_error("||", ms));
		else if (token[ft_what_after_redir(token)]->type == PIPE)
			return (ft_syntax_error("|", ms));
	}
	if (!ft_check_hd_end(token))
		return (ft_syntax_error("newline", ms));
	return (1);
}

int	ft_check_redir_dup(t_token **token)
{
	int	i;

	i = 0;
	while (token[i] && token[i + 1])
	{
		if (ft_type_redir(token[i]) && ft_type_redir(token[i + 1]))
			return (i + 1);
		i++;
	}
	return (0);
}

int	ft_what_after_redir(t_token **token)
{
	int	i;

	i = 0;
	while (token[i] && token[i + 1])
	{
		if (ft_type_redir(token[i]) && ft_type_operator(token[i + 1]))
			return (i + 1);
		i++;
	}
	return (0);
}

int	ft_check_redir_end(t_token **token)
{
	int	i;

	i = 1;
	while (token[i])
		i++;
	if (ft_type_redir(token[i - 1]))
		return (0);
	return (1);
}

int	ft_check_hd_end(t_token **token)
{
	int	i;

	i = 1;
	while (token[i])
		i++;
	if (token[i - 1]->type == R_HD)
		return (0);
	return (1);
}
