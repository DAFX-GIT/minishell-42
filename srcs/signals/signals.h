/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 17:06:45 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/16 11:55:07 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIGNALS_H
# define SIGNALS_H
# include "../minishell.h"

typedef struct s_ms	t_ms;

int					child_sig_handle(int sig);
void				init_signal(void);
int					handle_gstatus(t_ms *ms);

#endif