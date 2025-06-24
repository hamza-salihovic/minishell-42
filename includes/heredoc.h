/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/13 12:14:00 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/24 15:59:42 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HEREDOC_H
# define HEREDOC_H

# define CONTINUE_HEREDOC 420

//---------------------------STRUCTS---------------------------//

struct	s_command;
struct	s_redir;

//---------------------------FILES---------------------------//
//----------heredoc_core.c----------//

int		heredoc(char **file_name_ptr, char **delimiter, char **env);

//----------heredoc_setup.c----------//

int		next_heredoc_redir(struct s_command **command,
			struct s_redir **redirect);
int		count_heredocs(struct s_command *command);
char	**setup_heredocs(struct s_command *command, char **env);

//----------heredoc_utils.c----------//

int		handle_heredoc_signals(char *delimiter, char *input);
bool	has_quotes(char *str);
int		heredoc_cleanup(char ***file_names_ptr);

//----------heredoc_filename_generator.c----------//

char	*generate_unique_heredoc_filename(void);

//----------heredoc_expansion.c----------//

char	*expand_hd(char *current_str, const char **env);
void	go_to_valid_dollar_pos_hd(char **str);

//----------heredoc_expansion_fusion.c----------//

char	*perform_fusion_hd(char *str, char *placeholder, char *expanded_value);

#endif