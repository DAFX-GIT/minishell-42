/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 17:06:42 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 13:47:17 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "signals.h"
#include <sys/ioctl.h>

int	child_sig_handle(int sig)
{
	if (sig == SIGQUIT)
		write(2, "Quit (core dumped)\n", 19);
	if (sig == SIGSEGV)
		write(2, "Segmentation fault (core dumped)\n", 33);
	if (sig == SIGKILL)
		write(2, "Killed\n", 7);
	return (128 + sig);
}

int	handle_gstatus(t_ms *ms)
{
	if (g_status == 130)
	{
		g_status = 0;
		ms->l_e_s = 130;
		assign(ms, NULL, "?=130");
		soft_exit(ms);
		return (1);
	}
	return (0);
}

int	check_signals(void)
{
	if (g_status == 130)
	{
		rl_done = 1;
	}
	return (0);
}

void	handle_signal(int sig)
{
	(void)sig;
	if (g_status != STATE_HEREDOC)
		write(1, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 0);
	g_status = 130;
}

void	init_signal(void)
{
	struct sigaction	sa_int;
	struct sigaction	sa_quit;

	sa_int.sa_handler = &handle_signal;
	sigemptyset(&sa_int.sa_mask);
	sa_int.sa_flags = 0;
	sigaction(SIGINT, &sa_int, NULL);
	sa_quit.sa_handler = SIG_IGN;
	sigemptyset(&sa_quit.sa_mask);
	sa_quit.sa_flags = 0;
	sigaction(SIGQUIT, &sa_quit, NULL);
	rl_event_hook = check_signals;
}
