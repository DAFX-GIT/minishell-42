/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 11:55:57 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/17 13:26:14 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef AST_H
# define AST_H
# include "../minishell.h"

typedef struct s_token		t_token;
typedef struct s_ast_node	t_ast_node;
typedef struct s_redir		t_redir;
typedef struct s_ms			t_ms;

void		ft_free_redir(t_redir *redir);
t_redir		*ft_new_redir(int type, char *file, t_ms *ms);
void		ft_add_back_redir(t_redir **redir, t_redir *new_redir);
void		ft_make_redir(t_token **token, int i, t_redir **redir, t_ms *ms);
int			ft_make_redir_subshell(t_token **token, int i,
				t_redir **redir, t_ms *ms);
int			ft_choose_type(int type);
int			ft_type_redir(t_token *token);
int			ft_type_operator(t_token *token);
int			ft_as_redir(t_token **token, int i);
char		**ft_create_args(int *i, int j, t_token **token);
t_ast_node	*ft_ast(t_token **token, t_ms *ms);
t_ast_node	*ft_operator_node(t_token **token, t_ast_node *left_node,
				int *i, t_ms *ms);
t_ast_node	*ft_create_node(int type, char **args);
t_ast_node	*ft_make_command(t_token **token, int *i);
t_ast_node	*ft_command_node(t_token **token, int *i, t_ms *ms);
t_ast_node	*ft_make_ast(t_token **token, int *i, t_ms *ms);
t_ast_node	*ft_subshell(t_token **token, int *i, t_ms *ms);
void		ft_free_ast(t_ast_node *ast);

#endif