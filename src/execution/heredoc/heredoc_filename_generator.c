/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_filename_generator.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/22 12:01:55 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/29 16:30:41 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

/**
 * @brief Calculates the length of the identifier in a heredoc filename.
 *
 * Extracts and measures the identifier portion of a heredoc filename by
 * parsing the section between the "heredoc_" prefix and the ".tmp"
 * extension. The function starts scanning from position 8 (after
 * "heredoc_") and counts characters until it encounters a dot or
 * null terminator.
 *
 * @param file_name A pointer to the heredoc filename string to analyze.
 *                  Expected format is "heredoc_<identifier>.tmp".
 *
 * @return The length of the identifier portion as an integer.
 *
 * @note Assumes the filename follows the exact format
 *       "heredoc_<identifier>.tmp" without validation.
 * @note Does not perform null pointer checking on the input parameter.
 *
 * @warning Undefined behavior if file_name is NULL or doesn't follow
 *          the expected format.
 */
static int	get_identifier_len(char *file_name)
{
	char	*identifier;
	int		len;

	len = 1;
	identifier = file_name + 8;
	while (identifier[len] && identifier[len] != '.')
		len++;
	return (len);
}

/**
 * @brief Increments a character to the next value in base-62 sequence.
 *
 * Implements a base-62 numbering system by incrementing characters
 * through the sequence: digits (0-9), uppercase letters (A-Z),
 * lowercase letters (a-z), then wrapping back to '0'. This function
 * is used to generate unique identifiers for heredoc temporary files
 * by treating each character position as a digit in base-62.
 *
 * @param c The character to increment. Should be within the valid
 *          base-62 character set (0-9, A-Z, a-z).
 *
 * @return The next character in the base-62 sequence. Returns '0'
 *         when wrapping from 'z' back to the beginning.
 *
 * @note The sequence order is: 0-9 → A-Z → a-z → 0 (wrap around).
 * @note Characters outside the expected range will return '0'.
 */
static char	increment_char(char c)
{
	if (c < '9' || (c >= 'A' && c < 'Z') || (c >= 'a' && c < 'z'))
		return (c + 1);
	else if (c == '9')
		return ('A');
	else if (c == 'Z')
		return ('a');
	return ('0');
}

/**
 * @brief Generates a new identifier for the next heredoc filename.
 *
 * Creates a new identifier by incrementing the existing identifier
 * extracted from a heredoc filename. The function implements a base-62
 * numbering system using digits (0-9), uppercase letters (A-Z), and
 * lowercase letters (a-z). When incrementing causes overflow in all
 * positions, the identifier length is extended by appending a '0'.
 * The increment operation starts from the rightmost character and
 * propagates carries leftward, similar to arithmetic addition.
 *
 * @param file_name A pointer to the current heredoc filename string
 *                  containing the identifier to increment. Expected
 *                  format is "heredoc_<identifier>.tmp".
 *
 * @return A newly allocated string containing the incremented
 *         identifier, or NULL on memory allocation failure.
 *
 * @note The caller is responsible for freeing the returned string
 *       using free().
 * @note When all characters overflow (e.g., "zz" becomes "100"), a
 *       new '0' character is appended to extend the identifier length.
 * @note Uses ft_substr() and ft_strjoin() for string manipulation.
 *
 * @warning Returns NULL if memory allocation fails at any point.
 */
static char	*get_new_identifier(char *file_name)
{
	char	*new_identifier;
	char	*tmp_str;
	int		char_index;

	char_index = get_identifier_len(file_name);
	new_identifier = ft_substr(file_name, 8, char_index);
	if (!new_identifier)
		return (NULL);
	while (char_index > 0)
	{
		new_identifier[char_index
			- 1] = increment_char(new_identifier[char_index - 1]);
		if (new_identifier[char_index - 1] != '0')
			break ;
		char_index--;
	}
	if (char_index == 0)
	{
		tmp_str = ft_strjoin(new_identifier, "0");
		free(new_identifier);
		new_identifier = tmp_str;
	}
	return (new_identifier);
}

/**
 * @brief Generates the next unique heredoc filename based on existing name.
 *
 * Creates a new heredoc filename by extracting the identifier from the
 * provided filename, incrementing it using the base-62 system, and
 * reconstructing the complete filename with the "heredoc_" prefix and
 * ".tmp" extension. The function performs multiple string operations
 * to build the final filename while maintaining proper memory management
 * throughout the process.
 *
 * @param old_file_name A pointer to the current heredoc filename string
 *                      to increment. Must follow the format
 *                      "heredoc_<identifier>.tmp", or NULL.
 *
 * @return A newly allocated string containing the next filename in
 *         sequence, or NULL on memory allocation failure or if
 *         old_file_name is NULL.
 *
 * @note The caller is responsible for freeing the returned string
 *       using free().
 * @note Returns NULL immediately if old_file_name is NULL.
 * @note Calls std_error() and returns NULL on memory allocation
 *       failures during identifier generation.
 *
 * @warning Memory allocation failures during filename construction
 *          may result in partial cleanup and NULL return.
 */
static char	*generate_next_filename(char *old_file_name)
{
	char	*new_file_name;
	char	*tmp_str;

	if (!old_file_name)
		return (NULL);
	tmp_str = get_new_identifier(old_file_name);
	if (!tmp_str)
		return (std_error("dynamic_file_name.c/...", MEM_FAIL), NULL);
	new_file_name = ft_strjoin("heredoc_", tmp_str);
	free(tmp_str);
	if (!new_file_name)
		return (NULL);
	tmp_str = new_file_name;
	new_file_name = ft_strjoin(tmp_str, ".tmp");
	free(tmp_str);
	return (new_file_name);
}

/**
 * @brief Generates a unique heredoc temporary filename.
 *
 * Creates a unique temporary filename for heredoc operations by starting
 * with the base filename "heredoc_0.tmp" and incrementing the identifier
 * using a base-62 numbering system until a filename that doesn't exist
 * in the filesystem is found. The function uses the access() system call
 * with F_OK flag to check file existence. This ensures that each heredoc
 * operation gets a unique temporary file without conflicts.
 *
 * @return A newly allocated string containing a unique heredoc filename
 *         in the format "heredoc_<identifier>.tmp", or NULL on memory
 *         allocation failure.
 *
 * @note The caller is responsible for freeing the returned string
 *       using free().
 * @note Uses base-62 numbering system (0-9, A-Z, a-z) for identifier
 *       generation, allowing for 62^n possible combinations where n
 *       is the identifier length.
 * @note Filename format: "heredoc_<identifier>.tmp" where identifier
 *       starts at "0" and increments through the base-62 sequence.
 * @note Calls std_error() on memory allocation failures before
 *       returning NULL.
 *
 * @warning Function will loop indefinitely if filesystem is full and
 *          no unique filename can be created.
 */
char	*generate_unique_heredoc_filename(void)
{
	char	*file_name;
	char	*new_file_name;

	file_name = ft_strdup("heredoc_0.tmp");
	if (!file_name)
		return (std_error("dynamic_file_name.c/...", MEM_FAIL), NULL);
	while (access(file_name, F_OK) == 0)
	{
		new_file_name = generate_next_filename(file_name);
		free(file_name);
		if (!new_file_name)
			return (std_error("dynamic_file_name.c/...", MEM_FAIL), NULL);
		file_name = new_file_name;
	}
	return (file_name);
}
