/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_err.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 15:40:33 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 16:37:51 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	home_err(t_ms *ms)
{
	char	*toprint;

	toprint = ft_strjoin_p(ms->prog_name, ": cd: HOME not set\n", ms);
	write(2, toprint, ft_strlen(toprint));
	free(toprint);
}

void	arg_err(t_ms *ms)
{
	char	*toprint;

	toprint = ft_strjoin_p(ms->prog_name, ": cd: too many arguments\n", ms);
	write(2, toprint, ft_strlen(toprint));
	free(toprint);
}
