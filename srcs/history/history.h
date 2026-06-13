/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   history.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 17:24:00 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/13 14:01:30 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HISTORY_H
# define HISTORY_H
# include "../minishell.h"

void	ft_put_history(char *cmd, t_ms *ms);
void	ft_make_history(t_ms *ms);
void	ft_clear_current(t_ms *ms);

#endif