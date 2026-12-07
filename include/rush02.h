#ifndef RUSH02_H
# define RUSH02_H

# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>

typedef enum e_token_type
{
	TOK_NUMBER,
	TOK_COLON,
	TOK_WORD,
	TOK_NEWLINE,
	TOK_EOF
}	t_token_type;

typedef struct s_token
{
	t_token_type	type;
	char			*lexeme;
}	t_token;

typedef struct s_token_list
{
	t_token	*items;
	size_t	count;
}	t_token_list;

typedef struct s_entry
{
	char	*key;
	char	*value;
}	t_entry;

typedef struct s_dict
{
	t_entry	*entries;
	size_t	count;
}	t_dict;

typedef struct s_args
{
	const char	*number;
	const char	*dict_path;
}	t_args;

typedef struct s_buf
{
	char	*data;
	size_t	len;
	size_t	cap;
}	t_buf;

/* utils */
size_t		ft_strlen(const char *s);
int			ft_strcmp(const char *a, const char *b);
char		*ft_strdup(const char *s);
char		*ft_strndup(const char *s, size_t n);
void		*ft_memcpy(void *dst, const void *src, size_t n);
void		*ft_memset(void *dst, int c, size_t n);
int			ft_isdigit(int c);
int			ft_isblank(int c);
size_t		ft_utoa(unsigned int n, char *buf);
int			ft_putstr_fd(const char *s, int fd);

/* buffer */
int			buf_init(t_buf *b, size_t cap);
int			buf_append_mem(t_buf *b, const char *data, size_t n);
int			buf_append_str(t_buf *b, const char *s);
int			buf_append_char(t_buf *b, char c);
char		*buf_take(t_buf *b, size_t *len);
void		buf_free(t_buf *b);

/* args */
int			parse_args(int argc, char **argv, t_args *args);

/* file */
char		*read_file(const char *path, size_t *len);

/* lexer */
t_token_list	*lex(const char *src, size_t len);
void		token_list_free(t_token_list *list);

/* dictionary */
t_dict		*parse_tokens(const t_token_list *tokens);
t_dict		*dict_load(const char *path, int *io_error);
void		dict_free(t_dict *dict);
const char	*dict_get(const t_dict *dict, const char *key);

/* interpreter */
char		*interpret(const char *number, const t_dict *dict);

/* output */
int			output_line(const char *text);
int			error(void);
int			dict_error(void);

#endif
