/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell_gnl.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 13:58:50 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 13:46:11 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SHELL_GNL_H
# define SHELL_GNL_H
# include "../minishell.h"

void	soft_exit(t_ms *ms);
char	*clean(char *str, t_ms *ms, int state);
char	*extract(char *str, t_ms *ms, int state);
char	*gnl_strip_n(int fd);
void	shell_gnl(t_ms *ms);

#endif