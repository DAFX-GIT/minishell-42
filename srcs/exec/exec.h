/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 18:10:49 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 13:37:01 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXEC_H
# define EXEC_H

# include "../minishell.h"

typedef struct s_ms			t_ms;
typedef struct s_ast_node	t_ast_node;

int							redir_bk(t_ast_node *node, t_ms *ms);
void						restore_std(int bk_stdin, int bk_stdout);
void						run(t_ast_node *node, t_ms *ms);
int							fork_run_wait(t_ast_node *node, t_ms *ms);
void						print_error(t_ast_node *node, t_ms *ms, int err,
								int status);
char						*check_given_path(t_ast_node *node, t_ms *ms,
								int *status);
void						check_if_dir(t_ast_node *node, t_ms *ms);
int							check_builtin(t_ast_node *node, t_ms *ms);
int							exec_builtin(t_ast_node *node, t_ms *ms);
int							exec_cmd(t_ast_node *node, t_ms *ms);
int							exec_sub(t_ast_node *node, t_ms *ms);
int							exec_pipe(t_ast_node *left, t_ast_node *right,
								t_ms *ms);
int							exec(t_ast_node *node, t_ms *ms);
char						*search_path(char *cmd, t_ms *ms, int *status);
size_t						list_len(t_envll *envll);
char						**prep_envp(t_ms *ms);
int							handle_redir(t_ast_node *node, t_ms *ms);
char						*prep_path(t_ast_node *node, t_ms *ms, int *status);
int							check_exec(char *tmp);
void						free_path(char **path);
int							choose_builtin(t_ast_node *node, t_ms *ms);
int							assign_tmp(t_ast_node *node, t_ms *ms);
void						cpy_env_to_tmp(t_ms *ms);

#endif