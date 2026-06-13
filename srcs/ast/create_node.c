/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_node.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 12:33:58 by etessoer          #+#    #+#             */
/*   Updated: 2026/01/28 15:10:26 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ast.h"

t_ast_node	*ft_create_node(int type, char **args)
{
	t_ast_node	*new;

	new = malloc(sizeof(t_ast_node));
	if (!new)
		return (NULL);
	new->args = args;
	new->redir = NULL;
	new->type = type;
	new->left = NULL;
	new->right = NULL;
	return (new);
}
