/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 15:46:27 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 13:30:14 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	print_err_exit(char **strs, t_ms *ms)
{
	char	*to_print;

	to_print = ft_strjoin_p(ms->prog_name, ": ", ms);
	to_print = ft_strjoin_ff_p(to_print, "exit: ", ms);
	to_print = ft_strjoin_ff_p(to_print, strs[1], ms);
	to_print = ft_strjoin_ff_p(to_print, ": numeric argument required\n", ms);
	write(2, to_print, ft_strlen(to_print));
	ms->l_e_s = 2;
	free(to_print);
	free_all_exit(ms);
}

int	ft_exit(char **strs, t_ms *ms)
{
	unsigned char	c;
	char			*to_print;

	if (!ms->non_interactive)
		write(1, "exit\n", 5);
	if (!ft_strisdigit(strs[1]) || (strs[1] && strs[1][0] == 0))
		print_err_exit(strs, ms);
	if (strs[1] && strs[2] && strs[2][0])
	{
		to_print = ft_strjoin_p(ms->prog_name,
				": exit: too many arguments\n", ms);
		write(2, to_print, ft_strlen(to_print));
		free(to_print);
		return (1);
	}
	if (strs[1])
	{
		c = ft_atoi(strs[1]);
		ms->l_e_s = (int)c;
	}
	return (free_all_exit(ms), 2);
}
