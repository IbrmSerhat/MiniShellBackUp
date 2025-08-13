/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_redirects.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 15:56:48 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/13 16:08:39 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int check_redirects(t_token *tokens)
{
    t_token *current;

    if (!tokens)
        return (1);
    
    current = tokens;
    
    // İlk token pipe kontrolü
    if (current->type == TOKEN_PIPE)
        return (0);
    
    // Son token'a git ve pipe kontrolü
    while (current->next)
        current = current->next;
    if (current->type == TOKEN_PIPE)
        return (0);
    
    // Baştan tekrar dolaş ve redirect kontrolü
    current = tokens;
    while (current)
    {
        // Redirect token'larının ard arda olup olmadığını kontrol et
        if (current->type == TOKEN_REDIRECT_IN || 
            current->type == TOKEN_REDIRECT_OUT ||
            current->type == TOKEN_APPEND || 
            current->type == TOKEN_HEREDOC)
        {
            if (current->next && 
                (current->next->type == TOKEN_REDIRECT_IN ||
                 current->next->type == TOKEN_REDIRECT_OUT ||
                 current->next->type == TOKEN_APPEND ||
                 current->next->type == TOKEN_HEREDOC))
                return (0);
        }
        current = current->next;
    }
    
    return (1);
}