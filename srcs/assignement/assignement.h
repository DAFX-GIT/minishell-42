/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   assignement.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/07 12:46:54 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/16 11:56:35 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ASSIGNEMENT_H
# define ASSIGNEMENT_H
# include "../minishell.h"

typedef struct s_ms			t_ms;
typedef struct s_envll		t_envll;
typedef struct s_ast_node	t_ast_node;

char						**trunc_args(char **args, int i, t_ms *ms);
int							add_content(char *str, t_ms *ms, char *key, int i);
int							manual_assign(char *to_assign,
								t_ms *ms);
void						assign(t_ms *ms, t_ast_node *node, char *to_assign);
int							check_assign(char *str, t_ms *ms);

#endif