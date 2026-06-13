/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operator_node.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 12:33:35 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/17 13:25:14 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ast.h"

t_ast_node	*ft_operator_node(t_token **token, t_ast_node *left_node,
	int *i, t_ms *ms)
{
	t_ast_node	*new_node;

	new_node = ft_create_node(ft_choose_type(token[*i]->type), NULL);
	new_node->left = left_node;
	(*i) = (*i) + 1;
	if (token[*i]->type == L_PAREN)
	{
		(*i) = (*i) + 1;
		new_node->right = ft_subshell(token, i, ms);
	}
	else
		new_node->right = ft_command_node(token, i, ms);
	return (new_node);
}
