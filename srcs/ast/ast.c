/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/25 09:32:39 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 13:25:42 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ast.h"

t_ast_node	*ft_ast(t_token **token, t_ms *ms)
{
	t_ast_node	*ast;
	int			i;

	i = 0;
	ms->hd_nb = 0;
	ast = ft_make_ast(token, &i, ms);
	return (ast);
}

t_ast_node	*ft_subshell(t_token **token, int *i, t_ms *ms)
{
	t_ast_node	*sub_node;
	t_ast_node	*node;
	t_redir		*redir;
	int			nb_token;

	redir = NULL;
	node = ft_make_ast(token, i, ms);
	nb_token = ft_make_redir_subshell(token, *i, &redir, ms);
	sub_node = ft_create_node(NODE_PAREN, NULL);
	sub_node->left = node;
	sub_node->redir = redir;
	(*i) = (*i) + nb_token;
	return (sub_node);
}
