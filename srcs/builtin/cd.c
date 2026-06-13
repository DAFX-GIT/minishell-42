/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adastugu <adastugu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 15:46:18 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 16:17:57 by adastugu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*ft_get_home(t_ms *ms)
{
	t_envll	*env;

	env = attrib_head(ms);
	while (env)
	{
		if (!ft_strcmp(env->key, "HOME"))
			return (env->content);
		env = env->next;
	}
	return (NULL);
}

char	*ft_get_oldpwd(t_ms *ms)
{
	t_envll	*env;

	env = attrib_head(ms);
	while (env)
	{
		if (!ft_strcmp(env->key, "OLDPWD"))
			return (env->content);
		env = env->next;
	}
	return (NULL);
}

void	update_env(t_ms *ms, char *old_pwd)
{
	char	*to_assign;

	to_assign = ft_get_pwd(ms);
	to_assign = ft_strjoin_fs_p("PWD=", to_assign, ms);
	manual_assign(to_assign, ms);
	free(to_assign);
	to_assign = ft_strjoin_p("OLDPWD=", old_pwd, ms);
	manual_assign(to_assign, ms);
	free(to_assign);
}

int	ft_cd(char **strs, t_ms *ms)
{
	char	*home;
	char	*old_pwd;

	if (!strs)
		return (EXIT_FAILURE);
	if (strs[1] == 0 || (!ft_strcmp(strs[1], "--") && !strs[2]))
		home = ft_get_home(ms);
	else if ((strs[2] && ft_strcmp(strs[1], "--")) || (strs[2] && strs[3]))
		return (arg_err(ms), EXIT_FAILURE);
	else if (!ft_strcmp(strs[1], "-"))
		home = ft_get_oldpwd(ms);
	else if (ft_strcmp(strs[1], "--"))
		home = strs[1];
	else
		home = strs[2];
	if (home == NULL)
		return (home_err(ms), 1);
	old_pwd = ft_get_pwd(ms);
	if (chdir(home) == -1)
		return (free(old_pwd), perror("minishell: cd"), EXIT_FAILURE);
	update_env(ms, old_pwd);
	if (!ft_strcmp(strs[1], "-"))
		ft_pwd(ms);
	return (free(old_pwd), EXIT_SUCCESS);
}
