/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ini.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adastugu <adastugu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 14:32:11 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 16:29:13 by adastugu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ini.h"

char	*get_progname(char *av_zero)
{
	char	*progname;

	progname = ft_strrchr(av_zero, '/');
	if (progname)
		return (progname + 1);
	else
		return (av_zero);
}

void	ini_ms(t_ms *ms, char **av, char **envp)
{
	char	*to_assign;
	t_envll	*envll;
	int		haveopwd;

	haveopwd = 0;
	ms->prog_name = get_progname(av[0]);
	ms->envll = get_envll(envp, ms);
	if (!ms->prog_name || !ms->envll)
		return (ms->l_e_s = 1, free_all_exit(ms));
	assign(ms, NULL, "?=0");
	envll = ms->envll;
	while (envll)
	{
		if (!ft_strcmp(envll->key, "OLDPWD"))
			haveopwd = 1;
		envll = envll->next;
	}
	if (!haveopwd)
	{
		to_assign = ft_strjoin_fs_p("OLDPWD=", ft_get_pwd(ms), ms);
		manual_assign(to_assign, ms);
		free(to_assign);
	}
}

char	*get_old_shlvl(t_ms *ms)
{
	t_envll	*current;
	char	*old_shlvl;

	current = ms->envll;
	while (current)
	{
		if (!ft_strcmp(current->key, "SHLVL"))
		{
			old_shlvl = current->content;
			return (old_shlvl);
		}
		current = current->next;
	}
	return (NULL);
}

void	ft_set_shlvl(t_ms *ms)
{
	char	*old_shlvl;
	char	*new_shlvl;
	long	num_old_shlvl;
	int		num_new_shlvl;

	old_shlvl = get_old_shlvl(ms);
	num_old_shlvl = ft_atol(old_shlvl);
	if (num_old_shlvl >= 2147483647 || num_old_shlvl < 0)
		num_new_shlvl = 0;
	else
		num_new_shlvl = num_old_shlvl + 1;
	new_shlvl = ft_itoa_p(num_new_shlvl, ms);
	if (!new_shlvl)
		return (ms->l_e_s = 1, free_all_exit(ms), (void)0);
	new_shlvl = ft_strjoin_fs_p("SHLVL=", new_shlvl, ms);
	if (!new_shlvl)
		return (ms->l_e_s = 1, free_all_exit(ms), (void)0);
	(assign(ms, NULL, new_shlvl), free(new_shlvl));
}

int	check_tokens(t_ms *ms)
{
	if (!ms->tokens || !ms->tokens[0])
	{
		free_main_loop(ms);
		return (1);
	}
	return (0);
}
