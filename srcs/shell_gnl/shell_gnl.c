/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell_gnl.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 13:58:53 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 13:46:25 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "shell_gnl.h"

void	extract_input(t_ms *ms)
{
	if (!ms->getting_hd)
	{
		if (ms->cmd)
			free(ms->cmd);
		ms->cmd = extract(ms->input, ms, GENERAL);
	}
	else
	{
		if (ms->line)
			free(ms->line);
		ms->line = extract(ms->input, ms, GENERAL);
	}
	ms->input = clean(ms->input, ms, GENERAL);
}

void	gnl_stuff(t_ms *ms)
{
	if (!ms->getting_hd)
	{
		if (ms->input)
			free(ms->input);
		ms->input = gnl_strip_n(STDIN_FILENO);
		if (ms->input)
			return (shell_gnl(ms));
		else
			return (soft_exit(ms));
	}
	else
		ms->line = gnl_strip_n(STDIN_FILENO);
}

int	get_hd_input(t_ms *ms)
{
	if (ms->input)
		free(ms->input);
	ms->input = readline("> ");
	if (g_status == 130)
	{
		assign(ms, NULL, "?=130");
		ms->l_e_s = 130;
		soft_exit(ms);
		return (1);
	}
	if (!ms->input)
	{
		if (ms->line)
		{
			free(ms->line);
			ms->line = NULL;
		}
		return (1);
	}
	return (0);
}

int	get_input(t_ms *ms)
{
	if (ms->input)
		free(ms->input);
	ms->input = readline(ft_prompt(ms));
	if (ms->input && ms->input[0])
		ft_put_history(ms->input, ms);
	else
		return (1);
	return (0);
}

void	shell_gnl(t_ms *ms)
{
	if (ms->input && ms->input[0])
		return (extract_input(ms));
	else if (ms->non_interactive)
		return (gnl_stuff(ms));
	else
	{
		if (ms->getting_hd)
		{
			if (get_hd_input(ms))
				return ;
		}
		else
		{
			if (get_input(ms))
				return ;
		}
	}
	return (shell_gnl(ms));
}
