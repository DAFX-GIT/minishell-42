/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_check_ast.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adastugu <adastugu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 10:15:42 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/17 16:06:54 by adastugu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "syntax_check.h"

int	ft_check_syntax_ast_1(t_token **token, t_ms *ms)
{
	if (!ft_check_syntax_ast(token, ms))
		return (ms->l_e_s = 2, set_err_code(ms), free_main_loop(ms), 0);
	return (1);
}

int	ft_check_syntax_ast(t_token **token, t_ms *ms)
{
	if (!token[0])
		return (0);
	if (ft_nb_l_paren(token) > ft_nb_r_paren(token)
		|| ft_check_double_sub(token))
		return (ft_syntax_error("(", ms));
	if (ft_nb_l_paren(token) < ft_nb_r_paren(token))
		return (ft_syntax_error(")", ms));
	if (!ft_empty_paren(token))
		return (ft_syntax_error(")", ms));
	if (ft_cmd_after_paren(token))
		return (ft_syntax_error(token[ft_cmd_after_paren(token)]->content, ms));
	if (ft_cmd_before_paren(token))
		return (ft_syntax_error("(", ms));
	if (!ft_check_operator(token, ms))
		return (0);
	if (!ft_check_redir_end(token))
		return (ft_syntax_error("newline", ms));
	return (1);
}

int	ft_check_double_sub(t_token **token)
{
	int	i;

	i = 1;
	while (token[i])
	{
		if (token[i - 1]->type == R_PAREN && token[i]->type == L_PAREN)
			return (1);
		i++;
	}
	return (0);
}
