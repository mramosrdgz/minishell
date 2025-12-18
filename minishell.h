/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mariramo <mariramo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/18 08:04:00 by mariramo          #+#    #+#             */
/*   Updated: 2025/12/18 17:11:05 by mariramo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

// #include <  >

/* Estructuras globales */
typedef enum	e_token_type
{
	TOKEN_WORD, //palabras genéricas (p.e: "ls", "echo")
	TOKEN_PIPE, // "|" (pipe)
	TOKEN_REDIR_IN, // "<" (redirección de entrada)
	TOKEN_REDIR_OUT, // ">" (redirección de salida)
	TOKEN_APPEND, //">>" (redirección de salida con append)
	TOKEN_EOF // FIn de la entrada
}	t_token_type;

typedef struct	s_token
{
	char	*value; //contenido del token
	int		type; //tipo de token (word, pipe, redirect...)
	struct	s_token *next; //siguiente token
}	t_token;

typedef struct	s_cmd
{
	char	**args; //argumentos del comando (p.e: ["ls", "-l"])
	char	*input_redir; //redirección de entrada ("< file")
	char	*output_redir; //redirección de salida ("> file" o ">> file")
	int		append; //indicador para redirección ">>" (1 si es append, 0 si no)
	struct	s_cmd *next; //siguiente comando en caso de pipelines ("|")
}	t_cmd;

typedef struct	s_env
{
	char	*key; //nombre de la variable (p.e: "PATH")
	char	*value; //valor de la variable (p.e: "/bin:/usr/bin")
	struct	s_env *next; //siguiente variable del entorno
}	t_env;

#endif
