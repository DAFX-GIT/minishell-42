/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_ast.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adastugu <adastugu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 15:04:28 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/13 18:23:37 by adastugu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ast.h"

void	ft_free_ast(t_ast_node *ast)
{
	if (ast->left)
		ft_free_ast(ast->left);
	if (ast->right)
		ft_free_ast(ast->right);
	if (ast->args)
		ft_free_tab(ast->args);
	if (ast->redir)
		ft_free_redir(ast->redir);
	free(ast);
}

void	ft_free_redir(t_redir *redir)
{
	t_redir	*current;
	t_redir	*temp;

	current = redir;
	while (current)
	{
		temp = current->next;
		free(current->file);
		free(current);
		current = temp;
	}
}
