/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 10:58:03 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/25 10:46:23 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPANSION_H
# define EXPANSION_H

# include "../libft/libft.h"

struct	s_command;
struct	s_redir;

typedef struct s_fusion_data
{
	char		*fusion;
	char		*src;
	char		*begin;
	char		*placeholder;
	char		*value;

}				t_fusion_data;

typedef struct s_quote_state
{
	bool		in_single_quotes;
	bool		in_double_quotes;
}				t_quote_state;

# define MIN_WORD_COUNT 1
# define MAX_ARGS 4096

//----------expansion----------------//
char			*perform_fusion(char *str, char *placeholder,
					char *expanded_value);
char			*parse_var_name(char *input);
void			go_to_valid_dollar_pos(char **str);
int				expander_loop(struct s_command *commands, const char **env);
char			*expand(char *current_str, const char **env);

//----------process_commands----------//
int				process_command_redirections(struct s_command *curr,
					const char **env);
int				process_command_args(struct s_command **curr, const char **env);

// expansion_cleanup
void			cleanup_string_expansion(char *str, char *placeholder,
					char *expanded_str);
char			*cleanup_expansion_and_str_return(char *str, char *placeholder,
					char *expanded_str);

//----------word_splitting------------//
void			reconstruct_split(struct s_command **curr, int *i);

//----------word_splitting_helper-----//
char			**split_unquoted_str(char *str);
void			go_to_valid_dollar_pos(char **str);

//----------expansion_helpers---------//
int				is_re_valid_for_expansion(struct s_redir *curr_re);
bool			is_position_in_double_quotes(char *str, char *pos);

//----------redir_split.c-------------//
int				is_ambiguous_redirect(char **filename);
int				validate_redir_filename(struct s_redir *redir);

//----------quote_utils.c-------------//
t_quote_state	*build_quote_map(const char *str);
bool			is_position_quoted_fast(const t_quote_state *quote_map,
					int pos);
bool			is_word_boundary(char c, const t_quote_state *quote_map,
					int pos);

#endif
