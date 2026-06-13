/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ini.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adastugu <adastugu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 14:32:08 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 16:29:23 by adastugu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INI_H
# define INI_H
# include "../minishell.h"

typedef struct s_ms	t_ms;

void	ft_set_shlvl(t_ms *ms);
void	ini_ms(t_ms *ms, char **av, char **envp);
int		check_tokens(t_ms *ms);

#endif