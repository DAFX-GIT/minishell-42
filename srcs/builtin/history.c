/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   history.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/04 18:50:15 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/17 13:31:05 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"

void	ft_put_current_history(t_ms *ms)
{
	int		fd;
	int		fd2;
	char	*put_cmd;
	char	*cmd;

	fd = open("/tmp/history", O_RDWR | O_TRUNC);
	if (fd == -1)
		return ;
	close(fd);
	fd2 = open("/tmp/history", O_RDWR | O_APPEND);
	if (fd2 == -1)
		return ;
	fd = open("/tmp/current_history", O_RDWR);
	if (fd == -1)
		return ;
	cmd = get_next_line(fd);
	while (cmd != NULL)
	{
		put_cmd = ft_strndup_p(cmd, ft_strlen(cmd) - 1, ms);
		ft_putendl_fd(put_cmd, fd2);
		(free(put_cmd), free(cmd));
		cmd = get_next_line(fd);
	}
	close(fd);
	close(fd2);
}

int	ft_history(char *opt, t_ms *ms)
{
	int		fd;

	if (!ft_strcmp(opt, "-c"))
	{
		fd = open("/tmp/current_history", O_RDWR | O_TRUNC);
		if (fd == -1)
			return (0);
		close(fd);
		return (rl_clear_history(), 0);
	}
	if (!ft_strcmp(opt, "-w"))
		return (ft_put_current_history(ms), 0);
	return (1);
}
