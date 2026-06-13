/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 11:30:16 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/16 11:55:38 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FREE_H
# define FREE_H
# include "../minishell.h"

typedef struct s_ms		t_ms;
typedef struct s_token	t_token;

void					ft_free_token(t_token **token);
void					free_main_loop(t_ms *ms);
void					free_all(t_ms *ms);
void					free_all_exit(t_ms *ms);

#endif