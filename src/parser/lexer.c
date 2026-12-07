#include "rush02.h"

typedef struct s_lexer
{
	const char	*src;
	size_t		len;
	size_t		pos;
	int			in_value;
}	t_lexer;

static int	is_value_char(int c)
{
	return (c >= 32 && c <= 126);
}

static int	scan_value(t_lexer *lx, t_token *tok)
{
	size_t	start;
	size_t	end;
	char	c;

	while (lx->pos < lx->len && lx->src[lx->pos] == ' ')
		lx->pos++;
	if (lx->pos >= lx->len)
	{
		lx->in_value = 0;
		return (0);
	}
	c = lx->src[lx->pos];
	if (c == '\n')
	{
		if (tok)
		{
			tok->type = TOK_NEWLINE;
			tok->lexeme = NULL;
		}
		lx->pos++;
		lx->in_value = 0;
		return (1);
	}
	start = lx->pos;
	while (lx->pos < lx->len && lx->src[lx->pos] != '\n')
	{
		c = lx->src[lx->pos];
		if (c == '\r' && (lx->pos + 1 == lx->len
				|| lx->src[lx->pos + 1] == '\n'))
		{
			lx->pos++;
			continue ;
		}
		if (!is_value_char((unsigned char)c))
			return (-1);
		lx->pos++;
	}
	end = lx->pos;
	while (end > start
		&& (lx->src[end - 1] == ' ' || lx->src[end - 1] == '\r'))
		end--;
	if (end == start)
		return (-1);
	if (tok)
	{
		tok->type = TOK_WORD;
		tok->lexeme = ft_strndup(lx->src + start, end - start);
		if (!tok->lexeme)
			return (-1);
	}
	lx->in_value = 0;
	return (1);
}

static int	scan_next(t_lexer *lx, t_token *tok)
{
	size_t	start;
	char	c;

	if (lx->in_value)
		return (scan_value(lx, tok));
	while (lx->pos < lx->len && ft_isblank((unsigned char)lx->src[lx->pos]))
		lx->pos++;
	if (lx->pos >= lx->len)
		return (0);
	c = lx->src[lx->pos];
	if (c == '\n')
	{
		if (tok)
		{
			tok->type = TOK_NEWLINE;
			tok->lexeme = NULL;
		}
		lx->pos++;
		return (1);
	}
	if (c == ':')
	{
		if (tok)
		{
			tok->type = TOK_COLON;
			tok->lexeme = NULL;
		}
		lx->pos++;
		lx->in_value = 1;
		return (1);
	}
	if (ft_isdigit((unsigned char)c))
	{
		start = lx->pos;
		while (lx->pos < lx->len
			&& ft_isdigit((unsigned char)lx->src[lx->pos]))
			lx->pos++;
		if (tok)
		{
			tok->type = TOK_NUMBER;
			tok->lexeme = ft_strndup(lx->src + start, lx->pos - start);
			if (!tok->lexeme)
				return (-1);
		}
		return (1);
	}
	return (-1);
}

void	token_list_free(t_token_list *list)
{
	size_t	i;

	if (!list)
		return ;
	i = 0;
	while (i < list->count)
	{
		free(list->items[i].lexeme);
		i++;
	}
	free(list->items);
	free(list);
}

t_token_list	*lex(const char *src, size_t len)
{
	t_lexer			lx;
	t_token_list	*list;
	size_t			count;
	size_t			i;
	int				r;

	if (!src)
		return (NULL);
	lx.src = src;
	lx.len = len;
	lx.pos = 0;
	lx.in_value = 0;
	count = 0;
	while ((r = scan_next(&lx, NULL)) == 1)
		count++;
	if (r < 0)
		return (NULL);
	list = malloc(sizeof(*list));
	if (!list)
		return (NULL);
	list->items = malloc(sizeof(t_token) * (count + 1));
	if (!list->items)
	{
		free(list);
		return (NULL);
	}
	lx.pos = 0;
	lx.in_value = 0;
	i = 0;
	while (i < count)
	{
		r = scan_next(&lx, &list->items[i]);
		if (r != 1)
		{
			list->count = i;
			token_list_free(list);
			return (NULL);
		}
		i++;
	}
	list->items[i].type = TOK_EOF;
	list->items[i].lexeme = NULL;
	list->count = count + 1;
	return (list);
}
