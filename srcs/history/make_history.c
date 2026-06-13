/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   make_history.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 17:24:31 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/16 17:51:38 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "history.h"

void	ft_put_history(char *cmd, t_ms *ms)
{
	int		fd;
	int		fd2;

	add_history(cmd);
	fd = open("/tmp/history", O_RDWR | O_CREAT | O_APPEND, 0664);
	fd2 = open("/tmp/current_history", O_RDWR | O_CREAT | O_APPEND, 0664);
	if (fd < 0 || fd2 < 0)
	{
		if (fd > 2)
			close(fd);
		if (fd2 > 2)
			close(fd2);
		ms->l_e_s = 1;
		free_all_exit(ms);
	}
	ft_putendl_fd(cmd, fd);
	ft_putendl_fd(cmd, fd2);
	close(fd);
	close(fd2);
}

void	ft_make_history(t_ms *ms)
{
	char	*cmd;
	char	*put_cmd;
	int		fd;

	ft_clear_current(ms);
	fd = open("/tmp/history", O_RDWR | O_CREAT | O_APPEND, 0664);
	if (fd < 0)
	{
		ms->l_e_s = 1;
		free_all_exit(ms);
	}
	cmd = get_next_line(fd);
	while (cmd != NULL)
	{
		put_cmd = ft_strndup_p(cmd, ft_strlen(cmd) - 1, ms);
		add_history(put_cmd);
		free(put_cmd);
		free(cmd);
		cmd = get_next_line(fd);
	}
	close(fd);
}

void	ft_clear_current(t_ms *ms)
{
	int		fd2;

	fd2 = open("/tmp/current_history", O_RDWR | O_TRUNC | O_CREAT, 0664);
	if (fd2 < 0)
	{
		ms->l_e_s = 1;
		free_all_exit(ms);
	}
	close(fd2);
}
