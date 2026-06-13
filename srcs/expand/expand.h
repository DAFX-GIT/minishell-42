/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/07 11:27:56 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/13 15:33:19 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPAND_H
# define EXPAND_H
# include "../minishell.h"

# define Q_S '\x01'
# define Q_D '\x02'
# define B_S '\x03'

typedef struct s_var_param	t_var_param;
typedef struct s_clean		t_clean;
typedef struct s_envll		t_envll;
typedef struct s_ast_node	t_ast_node;
typedef struct s_redir		t_redir;
typedef struct s_all_list	t_all_list;

typedef struct s_info_wild
{
	t_list	**new_list;
	t_ms	*ms;
}	t_info_wild;

typedef struct s_var_bullshit
{
	int		i;
	int		j;
	int		type;
	char	*start;
	char	*end;
}	t_var_bullshit;

typedef struct s_var_senti
{
	int		i;
	int		j;
	int		type;
	char	*res;
}	t_var_senti;

typedef struct s_var_param
{
	int		i;
	int		j;
	int		type;
	int		len_var;
	char	*var;
	char	*before_var;
	char	*after_var;
}			t_var_param;

typedef struct s_var_split
{
	int	start;
	int	i;
	int	type;
}	t_var_split;

typedef struct s_hd_param
{
	int		i;
	int		j;
	int		len_hd;
	char	*before_hd;
	char	*after_hd;
}			t_hd_param;

typedef struct s_pattern
{
	int		i;
	int		j;
	int		last_star_i;
	int		last_star_j;
	int		type;
	int		last_type;
}			t_pattern;

typedef struct s_back_var
{
	char			*next_path;
	char			*tmp;
	int				hide;
}	t_back_var;

//-----check_pattern_utils.c-----
t_pattern	ft_setup_pattern(void);
int			ft_type_with_esc(char *arg, int j, int type);

//-----check_pattern.c-----
int			ft_check_pattern(char *file, char *pattern,
				t_pattern pat, t_ms *ms);
void		ft_star(t_pattern *pat, char *pattern);
void		ft_back_star(t_pattern *pat);
void		ft_classic(t_pattern *pat);

//-----expand_file_utils.c-----
void		ft_expand_file_var(char *arg, t_ms *ms, t_list **mid_list);
void		ft_ambigous_err(t_redir *redir, t_ms *ms);

//-----expand_file.c-----
void		ft_do_expand_file_var(t_list *head, t_ms *ms, t_list **mid_list);
void		ft_expand_file(t_redir *redir, t_ms *ms);
void		ft_expand_redir(t_redir **redir, t_ms *ms);

//-----expand_heredoc_utils.c-----
void		ft_search_var_heredoc(char **mots, t_ms *ms, t_hd_param *hd_param,
				char *var);
void		ft_replace_var_heredoc(char **mots, t_hd_param *hd_param,
				t_envll *current, t_ms *ms);
void		ft_suppr_var_heredoc(char **mots, t_hd_param *hd_param, t_ms *ms);
void		ft_oui_heredoc(char **mots, t_hd_param *hd_param, t_ms *ms);
char		**ft_found_heredoc(char *file, t_ms *ms);

//-----expand_heredoc.c-----
void		ft_expand_heredoc(char *file, t_ms *ms);
void		ft_change_heredoc(char **mots, char *file);
void		ft_expand_var_arg_heredoc(char **mots, int i, t_ms *ms);
void		ft_expand_var_heredoc(char **mots, t_ms *ms);
void		ft_do_var_heredoc(char **mots, t_ms *ms, t_hd_param *hd_param);

//-----expand_tild.c-----
void		ft_expand_tild(t_list **mid_list, t_ms *ms);

//-----expand_utils_2.c-----
int			ft_type_senti(char *args, int j, int type);
int			ft_type(char *args, int j, int type);
int			ft_as_var_to_exp(char *arg);
int			ft_as_wild_to_exp(char *arg);
void		ft_non(char *arg, t_var_param *v_param, t_ms *ms);

//-----expand_utils_3.c-----
int			ft_nb_pattern(char *arg);
char		**ft_trsfm_list_in_args(t_list **head, t_ms *ms);
void		ft_create_list(t_list **head, char **args, t_ms *ms);
void		ft_del_the_cringe_dollar(char **args, t_ms *ms);
void		ft_del_the_cringe_dollar_file(char *args, t_ms *ms);

//-----expand_utils_4.c-----
t_all_list	ft_setup_list(void);

//-----expand_utils.c-----
int			ft_is_correct(char c);
int			ft_len_var(char *var, int j);
int			ft_as_var_arg(char *args);
int			ft_is_assignement(char *arg);
int			ft_is_wildcard(char c);

//-----expand_var_utils.c-----
char		*ft_make_new_args(char *arg, char *var_content,
				t_var_param *v_param, t_ms *ms);;
char		*ft_replace_var(char *arg, char *var_content,
				t_var_param *v_param, t_ms *ms);
char		*ft_suppr_var(char *arg, t_var_param *v_param, t_ms *ms);
void		ft_add_split_word(t_list **mid_list, char *current,
				t_var_split *v_split, t_ms *ms);

//-----expand_var.c-----
void		ft_expand_var(char *arg, t_ms *ms, t_list **mid_list);
char		*ft_expand_this_var(char *arg, t_ms *ms, t_var_param *v_param);
char		*ft_search_var(char *arg, t_ms *ms, t_var_param *v_param);
void		ft_maybe_split(t_var_param *v_param, t_list **mid_list,
				char *current, t_ms *ms);
void		ft_split_expanded_word(t_list **mid_list, char *current, t_ms *ms);

//-----expand_wildcard_utils.c-----
void		ft_addlst_tolst(t_list **lst1, t_list **lst2, t_ms *ms);
void		ft_kill_path(t_list **lst, t_ms *ms);
int			ft_set_hide(char **pattern, int i);
void		ft_sort_files_lst(t_list **new_list);

//-----expand_wildcard.c-----

void		ft_backtracking_ouuu(char *path, char **pattern, int i,
				t_info_wild info);
void		ft_expand_wild_back(char *arg, t_list **new_list, t_ms *ms);
char		**ft_make_all_pattern(char *arg, t_ms *ms);
char		*ft_make_this_pattern(char *arg, int start, int *i, t_ms *ms);
char		*ft_make_first_path(char *arg, t_ms *ms);

//-----expand.c-----
void		ft_expand(t_ast_node *ast, t_ms *ms);
void		ft_do_expand(t_ast_node *ast, t_ms *ms);
void		ft_do_expand_wild(t_list *mid_list, t_list **new_list, t_ms *ms);
void		ft_do_expand_var(t_list *head, t_ms *ms, t_list **mid_list);
void		ft_clear_all_lst(t_all_list *lst);

//-----inter.c-----
int			ft_check_inter(char c, char *pattern, int *j, t_ms *ms);
int			ft_check_inter_inter(char c, char *inter);
int			ft_check_inter_n_inter(char c, char *inter);
int			ft_check_inter_normal(char c, char *inter);
int			ft_check_inter_n_normal(char c, char *inter);

//-----sentinel.c-----
void		ft_backslash_sentinel(char *s, t_var_senti *senti);
char		*ft_quote_to_sentinel(char *s, t_ms *ms);
void		ft_squote_sentinel(t_var_senti *senti);
void		ft_dquote_sentinel(t_var_senti *senti);
char		*ft_remove_sentinels(char *s, t_ms *ms);

//-----utils_inter.c-----
char		*ft_make_inter(char *pattern, int len_inter, int *j, t_ms *ms);
int			ft_type_inter(char *inter, int len_inter);
int			ft_len_inter(char *pattern, int j);

#endif