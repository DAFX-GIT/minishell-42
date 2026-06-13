/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adastugu <adastugu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/25 15:20:08 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/12 17:13:30 by adastugu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LEXER_H
# define LEXER_H
# include "../minishell.h"

typedef struct s_token	t_token;

int						is_double_delem(char *cmd);
int						attrib_type(char *cmd);
void					cc_ls(char c, int *lexer_state);
int						is_delimiter(char c, int lexer_state);
int						lexer_strlen(char *cmd, int lexer_state);
char					*token_dup(char *cmd, int lexer_state, int *i,
							t_ms *ms);
int						count_tokens(char *cmd, int lexer_state);
t_token					**lexer_split(char *cmd, t_token **tokens,
							int lexer_state, t_ms *ms);
void					ft_free_token(t_token **token);
t_token					**print_lexer(t_token **tokens);

#endif