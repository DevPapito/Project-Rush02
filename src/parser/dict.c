#include "rush02.h"

void	dict_free(t_dict *dict)
{
	size_t	i;

	if (!dict)
		return ;
	i = 0;
	while (i < dict->count)
	{
		free(dict->entries[i].key);
		free(dict->entries[i].value);
		i++;
	}
	free(dict->entries);
	free(dict);
}

const char	*dict_get(const t_dict *dict, const char *key)
{
	size_t	i;

	if (!dict || !key)
		return (NULL);
	i = 0;
	while (i < dict->count)
	{
		if (ft_strcmp(dict->entries[i].key, key) == 0)
			return (dict->entries[i].value);
		i++;
	}
	return (NULL);
}

t_dict	*dict_load(const char *path, int *io_error)
{
	char			*src;
	size_t			len;
	t_token_list	*tokens;
	t_dict			*dict;

	if (io_error)
		*io_error = 0;
	src = read_file(path, &len);
	if (!src)
	{
		if (io_error)
			*io_error = 1;
		return (NULL);
	}
	tokens = lex(src, len);
	free(src);
	if (!tokens)
		return (NULL);
	dict = parse_tokens(tokens);
	token_list_free(tokens);
	return (dict);
}
