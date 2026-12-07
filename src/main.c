#include "rush02.h"

int	main(int argc, char **argv)
{
	t_args	args;
	t_dict	*dict;
	char	*text;
	int		io_error;

	if (!parse_args(argc, argv, &args))
		return (error());
	dict = dict_load(args.dict_path, &io_error);
	if (!dict)
	{
		if (io_error)
			return (error());
		return (dict_error());
	}
	text = interpret(args.number, dict);
	if (!text)
	{
		dict_free(dict);
		return (dict_error());
	}
	if (!output_line(text))
	{
		free(text);
		dict_free(dict);
		return (error());
	}
	free(text);
	dict_free(dict);
	return (0);
}
