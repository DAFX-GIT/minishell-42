/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/12 16:50:31 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 13:30:41 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"

int	is_valid_identifier(char *str)
{
	int	i;

	i = 0;
	if (!str[i] || (!ft_isalpha(str[i]) && str[i] != '_'))
		return (0);
	i++;
	while (str[i] && str[i] != '=')
	{
		if (str[i] == '+' && str[i + 1] == '=')
			break ;
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

void	print_err_export(char *arg, t_ms *ms)
{
	char	*to_print;

	to_print = ft_strjoin_p(ms->prog_name, ": ", ms);
	to_print = ft_strjoin_ff_p(to_print, "export: ", ms);
	to_print = ft_strjoin_ff_p(to_print, arg, ms);
	to_print = ft_strjoin_ff_p(to_print, ": not a valid identifier\n", ms);
	write(2, to_print, ft_strlen(to_print));
	free(to_print);
	ms->l_e_s = 1;
}
