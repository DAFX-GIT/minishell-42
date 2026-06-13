/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_core.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 12:24:27 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/17 13:25:38 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ast.h"

static t_ast_node	*ft_make_op_node(int type, t_ast_node *left,
		t_ast_node *right)
{
	t_ast_node	*node;

	node = ft_create_node(ft_choose_type(type), NULL);
	node->left = left;
	node->right = right;
	return (node);
}

static t_ast_node	*ft_parse_primary(t_token **token, int *i, t_ms *ms)
{
	if (!token[*i])
		return (NULL);
	if (token[*i]->type == L_PAREN)
	{
		(*i) = (*i) + 1;
		return (ft_subshell(token, i, ms));
	}
	return (ft_command_node(token, i, ms));
}

static t_ast_node	*ft_parse_pipe(t_token **token, int *i, t_ms *ms)
{
	t_ast_node	*left;
	t_ast_node	*right;
	int			type;

	left = ft_parse_primary(token, i, ms);
	while (token[*i] && token[*i]->type == PIPE)
	{
		type = token[*i]->type;
		(*i) = (*i) + 1;
		right = ft_parse_primary(token, i, ms);
		left = ft_make_op_node(type, left, right);
	}
	return (left);
}

static t_ast_node	*ft_parse_and_or(t_token **token, int *i, t_ms *ms)
{
	t_ast_node	*left;
	t_ast_node	*right;
	int			type;

	left = ft_parse_pipe(token, i, ms);
	while (token[*i] && (token[*i]->type == AND || token[*i]->type == OR))
	{
		type = token[*i]->type;
		(*i) = (*i) + 1;
		right = ft_parse_pipe(token, i, ms);
		left = ft_make_op_node(type, left, right);
	}
	return (left);
}

t_ast_node	*ft_make_ast(t_token **token, int *i, t_ms *ms)
{
	t_ast_node	*node;

	node = ft_parse_and_or(token, i, ms);
	if (token[*i] && token[*i]->type == R_PAREN)
		(*i) = (*i) + 1;
	return (node);
}
