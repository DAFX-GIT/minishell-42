/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adastugu <adastugu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 15:07:52 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 15:41:36 by adastugu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTIN_H
# define BUILTIN_H
# include "../minishell.h"

typedef struct s_envll	t_envll;
typedef struct s_ms		t_ms;

void					home_err(t_ms *ms);
void					arg_err(t_ms *ms);
t_envll					*attrib_head(t_ms *ms);
int						is_valid_identifier(char *str);
void					print_err_export(char *arg, t_ms *ms);
int						ft_export(char **strs, t_ms *ms);
int						ft_unset(char **strs, t_ms *ms);
int						ft_echo(char **strs);
int						ft_env(t_ms *ms);
int						ft_exit(char **strs, t_ms *ms);
int						ft_cd(char **strs, t_ms *ms);
int						ft_pwd(t_ms *ms);
int						ft_history(char *opt, t_ms *ms);
char					*ft_get_home(t_ms *ms);
char					*ft_get_pwd(t_ms *ms);

#endif
