/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 18:37:39 by vpoka             #+#    #+#             */
/*   Updated: 2025/04/29 15:16:47 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

# include "minishell.h"

//---------------------------UTILS---------------------------//
//----------arrays.c----------//

int		get_array_length(const void **array);
void	free_ptr_array(void **array);
char	**duplicate_str_array(const char **array);
int		get_var_pos(char *var, const char **envp);

//---------------------------PWD---------------------------//`
//----------pwd.c----------//

int		b_pwd(void);

//---------------------------EXIT---------------------------//
//----------exit.c----------//

int		b_exit(bool interactive, int last_exit, char **args);

//---------------------------ENV---------------------------//
//----------env.c----------//

int		b_env(char **envp);

//---------------------------EXPORT---------------------------//
//----------export.c----------//
//----------export_without_args.c----------//

int		print_all(const char **envp);

#endif