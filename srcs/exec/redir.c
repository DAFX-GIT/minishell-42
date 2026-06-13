/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 13:47:24 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 13:34:36 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

int	get_fd_redir(t_ms *ms, t_redir *current)
{
	int	fd;

	if (current->type == R_OUT)
		fd = open(current->file, O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (current->type == R_APPEND)
		fd = open(current->file, O_WRONLY | O_CREAT | O_APPEND, 0664);
	if (current->type == R_IN)
		fd = open(current->file, O_RDONLY);
	if (current->type == R_HD)
		ft_expand_heredoc(current->file, ms);
	if (current->type == R_HD || current->type == R_HD_NO)
		fd = open(current->file, O_RDONLY);
	return (fd);
}

void	redir_err(t_redir *current, t_ms *ms)
{
	char	*to_print;

	to_print = ft_strjoin_p(ms->prog_name, ": ", ms);
	to_print = ft_strjoin_ff_p(to_print, current->file, ms);
	perror(to_print);
	free(to_print);
}

int	handle_redir(t_ast_node *node, t_ms *ms)
{
	int		fd;
	t_redir	*current;

	fd = 0;
	current = node->redir;
	while (current)
	{
		if (!current->file)
			return (EXIT_FAILURE);
		fd = get_fd_redir(ms, current);
		if (fd < 0 && current->file)
			redir_err(current, ms);
		if (fd < 0)
			return (EXIT_FAILURE);
		if (current->type == R_IN || current->type == R_HD
			|| current->type == R_HD_NO)
			dup2(fd, STDIN_FILENO);
		if (current->type == R_OUT || current->type == R_APPEND)
			dup2(fd, STDOUT_FILENO);
		close(fd);
		if (current->type == R_HD || current->type == R_HD_NO)
			unlink(current->file);
		current = current->next;
	}
	return (EXIT_SUCCESS);
}
