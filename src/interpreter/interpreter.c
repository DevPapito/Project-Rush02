#include "rush02.h"

static int	append_group(t_buf *out, const t_dict *dict, unsigned int value)
{
	char			key[4];
	const char		*word;
	unsigned int	rest;

	rest = value;
	if (rest >= 100)
	{
		key[0] = (char)('0' + rest / 100);
		key[1] = '\0';
		word = dict_get(dict, key);
		if (!word)
			return (0);
		if (!buf_append_str(out, word) || !buf_append_char(out, ' '))
			return (0);
		word = dict_get(dict, "100");
		if (!word || !buf_append_str(out, word))
			return (0);
		rest %= 100;
		if (rest > 0 && !buf_append_char(out, ' '))
			return (0);
	}
	if (rest >= 20 && rest % 10 != 0)
	{
		ft_utoa(rest / 10 * 10, key);
		word = dict_get(dict, key);
		if (!word || !buf_append_str(out, word) || !buf_append_char(out, '-'))
			return (0);
		key[0] = (char)('0' + rest % 10);
		key[1] = '\0';
		word = dict_get(dict, key);
		if (!word)
			return (0);
		return (buf_append_str(out, word));
	}
	if (rest > 0)
	{
		ft_utoa(rest, key);
		word = dict_get(dict, key);
		if (!word)
			return (0);
		return (buf_append_str(out, word));
	}
	return (1);
}

static char	*scale_key(size_t index)
{
	char	*key;
	size_t	zeros;

	if (index > ((size_t)-1 - 2) / 3)
		return (NULL);
	zeros = index * 3;
	key = malloc(zeros + 2);
	if (!key)
		return (NULL);
	key[0] = '1';
	ft_memset(key + 1, '0', zeros);
	key[zeros + 1] = '\0';
	return (key);
}

char	*interpret(const char *number, const t_dict *dict)
{
	t_buf			out;
	const char		*zero;
	const char		*scale;
	char			*key;
	size_t			start;
	size_t			len;
	size_t			groups;
	size_t			first;
	size_t			group;
	size_t			pos;
	size_t			group_len;
	size_t			scale_index;
	size_t			k;
	unsigned int	value;
	int				first_part;

	if (!number || !dict)
		return (NULL);
	start = 0;
	while (number[start] == '0' && number[start + 1])
		start++;
	number += start;
	len = ft_strlen(number);
	if (len == 0)
		return (NULL);
	k = 0;
	while (k < len)
	{
		if (!ft_isdigit((unsigned char)number[k]))
			return (NULL);
		k++;
	}
	if (!buf_init(&out, 64))
		return (NULL);
	if (len == 1 && number[0] == '0')
	{
		zero = dict_get(dict, "0");
		if (!zero || !buf_append_str(&out, zero))
		{
			buf_free(&out);
			return (NULL);
		}
		return (buf_take(&out, NULL));
	}
	groups = (len + 2) / 3;
	first = len % 3;
	if (first == 0)
		first = 3;
	pos = 0;
	group = 0;
	first_part = 1;
	while (group < groups)
	{
		group_len = 3;
		if (group == 0)
			group_len = first;
		value = 0;
		k = 0;
		while (k < group_len)
		{
			value = value * 10 + (unsigned int)(number[pos + k] - '0');
			k++;
		}
		pos += group_len;
		if (value != 0)
		{
			if (!first_part && !buf_append_char(&out, ' '))
			{
				buf_free(&out);
				return (NULL);
			}
			if (!append_group(&out, dict, value))
			{
				buf_free(&out);
				return (NULL);
			}
			scale_index = groups - 1 - group;
			if (scale_index > 0)
			{
				key = scale_key(scale_index);
				if (!key)
				{
					buf_free(&out);
					return (NULL);
				}
				scale = dict_get(dict, key);
				free(key);
				if (!scale || !buf_append_char(&out, ' ')
					|| !buf_append_str(&out, scale))
				{
					buf_free(&out);
					return (NULL);
				}
			}
			first_part = 0;
		}
		group++;
	}
	return (buf_take(&out, NULL));
}
