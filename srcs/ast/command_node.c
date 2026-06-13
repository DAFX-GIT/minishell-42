/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_node.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adastugu <adastugu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 12:23:36 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/09 15:11:22 by adastugu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ast.h"

t_ast_node	*ft_command_node(t_token **token, int *i, t_ms *ms)
{
	t_ast_node	*new_node;
	t_redir		*redir;

	redir = NULL;
	if (ft_as_redir(token, *i))
		ft_make_redir(token, *i, &redir, ms);
	new_node = ft_make_command(token, i);
	new_node->redir = redir;
	return (new_node);
}

t_ast_node	*ft_make_command(t_token **token, int *i)
{
	int			len;
	int			j;
	t_ast_node	*new_node;

	len = 0;
	j = 0;
	while (token[*i] && (token[*i]->type == WORD || ft_type_redir(token[*i])))
	{
		while (token[*i + len + j] && (token[*i + len + j]->type == WORD
				|| ft_type_redir(token[*i + len + j])))
		{
			if (token[*i + len + j]->type == WORD && (*i + len + j == 0
					|| !ft_type_redir(token[*i + len + j - 1])))
				len++;
			else if (len == 0)
				(*i) = (*i) + 1;
			else
				j++;
		}
		new_node = ft_create_node(NODE_CMD, ft_create_args(i, len, token));
	}
	return (new_node);
}

char	**ft_create_args(int *i, int len, t_token **token)
{
	char	**args;
	int		index;

	args = malloc(sizeof(char *) * (len + 1));
	if (!args)
		return (NULL);
	index = 0;
	while (token[*i] && (token[*i]->type == WORD || ft_type_redir(token[*i])))
	{
		if (token[*i]->type == WORD && (*i == 0
				|| !ft_type_redir(token[*i - 1])))
		{
			args[index] = ft_strdup(token[*i]->content);
			index++;
		}
		(*i) = (*i) + 1;
	}
	args[index] = NULL;
	return (args);
}
