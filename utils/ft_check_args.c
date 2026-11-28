#include "push_swap.h"

int ft_check_strategy(char *strategy);
int	ft_check_stack(int start, char **argv);




int	ft_check_args(char **argv, char **strategy, int *bench)
{
	
// push_swap --adaptive 0 one 2 3 Error
// push_swap --simple 3 2 3 Error

// --simple
// --medium
// --complex
// --adaptive


	// check if `--bench` mode enable
	if (argv[0] == "--bench")
	{
		*bench = 1;
		if (argv[1] == "--simple" || argv[1] == "--medium" || argv[1] == "--complex" || argv[1] == "--adaptive")
			strategy = argv[1];
		else
			ft_check_stack(1, argv);

	}
	else if (argv[0] == "--simple" || argv[0] == "--medium" || argv[0] == "--complex" || argv[0] == "--adaptive")
	{
		strategy = argv[0];
		ft_check_stack(1, argv);
	}


	return 0;
}
