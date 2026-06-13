/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 15:46:13 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/16 16:40:30 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*ft_get_pwd(t_ms *ms)
{
	size_t	size;
	char	*buf;

	size = 1024;
	buf = malloc(size);
	if (!buf)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	while (!getcwd(buf, size))
	{
		free(buf);
		size = size * 2;
		buf = malloc(size);
		if (!buf)
			return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	}
	return (buf);
}

int	ft_pwd(t_ms *ms)
{
	char	*buf;

	buf = ft_get_pwd(ms);
	if (!buf)
		return (ms->l_e_s = 1, free_all_exit(ms), 1);
	write(1, buf, ft_strlen(buf));
	write(1, "\n", 1);
	free(buf);
	return (EXIT_SUCCESS);
}
