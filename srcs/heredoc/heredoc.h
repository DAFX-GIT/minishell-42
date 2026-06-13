/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/05 13:18:11 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 14:54:31 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HEREDOC_H
# define HEREDOC_H
# include "../minishell.h"

int		check_nl(char *str);
int		check_heredoc(t_ms *ms);
int		get_heredoc(char *delimiter, t_ms *ms);
int		ft_len_delimiter(char *cmd, int i);
void	ft_clean_delimiter(char *delimiter, t_ms *ms);
void	ft_strip_quotes_backslash(char *delimiter);
void	ft_del_the_cringe_dollar_hd(char *args, t_ms *ms);
void	print_err_hd(t_ms *ms, char *delimiter);
int		check_nl(char *str);
int		ft_len_delimiter(char *cmd, int state);

#endif