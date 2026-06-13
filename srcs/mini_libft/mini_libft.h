/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mini_libft.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adastugu <adastugu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/16 16:52:59 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/17 14:00:34 by adastugu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINI_LIBFT_H
# define MINI_LIBFT_H
# include "../minishell.h"

typedef struct s_ms	t_ms;

t_list	*ft_lstnew_p(char *content, t_ms *ms);
char	*ft_ultoa_p(unsigned long n, t_ms *ms);
char	*ft_itoa_p(int n, t_ms *ms);
char	**ft_split_p(char const *s, char c, t_ms *ms);
char	**ft_split_whitespace_p(char const *s, t_ms *ms);
char	*ft_strdup_p(const char *s, t_ms *ms);
char	*ft_strjoin_df_p(char *s1, char *s2, t_ms *ms);
char	*ft_strjoin_fs_p(char *s1, char *s2, t_ms *ms);
char	*ft_strjoin_ff_p(char *s1, char const *s2, t_ms *ms);
char	*ft_strjoin_p(char const *s1, char const *s2, t_ms *ms);
char	*ft_strndup_p(const char *s1, size_t n, t_ms *ms);

#endif