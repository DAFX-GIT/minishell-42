/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_check.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 14:04:14 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/13 17:11:08 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SYNTAX_CHECK_H
# define SYNTAX_CHECK_H
# include "../minishell.h"

typedef struct s_token		t_token;

int	ft_syntax_error(char *unexpected_token, t_ms *ms);
int	ft_check_quote(char *cmd, t_ms *ms);
int	ft_check_dquote(char *cmd, int *i);
int	ft_check_squote(char *cmd, int *i);
int	ft_check_syntax(char *cmd, t_ms *ms);
int	ft_check_syntax_ast(t_token **token, t_ms *ms);
int	ft_nb_l_paren(t_token **token);
int	ft_nb_r_paren(t_token **token);
int	ft_empty_paren(t_token **token);
int	ft_cmd_after_paren(t_token **token);
int	ft_cmd_before_paren(t_token **token);
int	ft_check_operator(t_token **token, t_ms *ms);
int	ft_check_pipe(t_token **token);
int	ft_check_and(t_token **token);
int	ft_check_or(t_token **token);
int	ft_check_redir(t_token **token, t_ms *ms);
int	ft_check_redir_dup(t_token **token);
int	ft_check_redir_end(t_token **token);
int	ft_check_double_sub(t_token **token);
int	ft_check_syntax_ast_1(t_token **token, t_ms *ms);
int	ft_check_hd_end(t_token **token);
int	ft_what_after_redir(t_token **token);

#endif