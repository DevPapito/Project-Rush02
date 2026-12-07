#include "rush02.h"

static char	*normalize_key(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i] == '0' && s[i + 1])
		i++;
	return (ft_strdup(s + i));
}

static int	has_key(const t_dict *dict, const char *key)
{
	size_t	i;

	i = 0;
	while (i < dict->count)
	{
		if (ft_strcmp(dict->entries[i].key, key) == 0)
			return (1);
		i++;
	}
	return (0);
}

t_dict	*parse_tokens(const t_token_list *tokens)
{
	t_dict	*dict;
	size_t	i;
	size_t	count;
	size_t	e;
	char	*key;
	char	*value;

	if (!tokens || !tokens->items)
		return (NULL);
	i = 0;
	count = 0;
	while (tokens->items[i].type != TOK_EOF)
	{
		if (tokens->items[i].type == TOK_NEWLINE)
		{
			i++;
			continue ;
		}
		if (tokens->items[i].type != TOK_NUMBER)
			return (NULL);
		i++;
		if (tokens->items[i].type != TOK_COLON)
			return (NULL);
		i++;
		if (tokens->items[i].type != TOK_WORD)
			return (NULL);
		i++;
		if (tokens->items[i].type == TOK_NEWLINE)
			i++;
		else if (tokens->items[i].type != TOK_EOF)
			return (NULL);
		count++;
	}
	dict = malloc(sizeof(*dict));
	if (!dict)
		return (NULL);
	dict->entries = NULL;
	dict->count = 0;
	if (count == 0)
		return (dict);
	dict->entries = malloc(sizeof(t_entry) * count);
	if (!dict->entries)
	{
		free(dict);
		return (NULL);
	}
	i = 0;
	e = 0;
	while (e < count)
	{
		while (tokens->items[i].type == TOK_NEWLINE)
			i++;
		if (tokens->items[i].type != TOK_NUMBER)
			break ;
		key = normalize_key(tokens->items[i].lexeme);
		i++;
		if (tokens->items[i].type != TOK_COLON)
		{
			free(key);
			break ;
		}
		i++;
		if (tokens->items[i].type != TOK_WORD)
		{
			free(key);
			break ;
		}
		value = ft_strdup(tokens->items[i].lexeme);
		i++;
		if (!key || !value)
		{
			free(key);
			free(value);
			dict_free(dict);
			return (NULL);
		}
		if (has_key(dict, key))
		{
			free(key);
			free(value);
			dict_free(dict);
			return (NULL);
		}
		dict->entries[e].key = key;
		dict->entries[e].value = value;
		dict->count++;
		e++;
		if (tokens->items[i].type == TOK_NEWLINE)
			i++;
	}
	if (e != count)
	{
		dict_free(dict);
		return (NULL);
	}
	return (dict);
}
