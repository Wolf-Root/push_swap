/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_all.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaboualk <yaboualk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: Invalid date        by cludes test       #+#    #+#             */
/*   Updated: 2026/12/05 13:53:10 by yaboualk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*     ./test_all             parsing + operations, with valgrind             */
/*     ./test_all --fast      the same, without valgrind (much faster)        */
/*     ./test_all parsing     only the parsing tests (they run ./push_swap)   */
/*     ./test_all ops         only the operations tests                       */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <poll.h>
#include <signal.h>
#include <time.h>
#include <sys/wait.h>
#include "includes/push_swap.h"

#define TT_GREEN "\033[0;32m"
#define TT_RED   "\033[0;31m"
#define TT_BLUE  "\033[0;34m"
#define TT_RESET "\033[0m"

static int	g_pass;
static int	g_fail;
static int	g_valgrind;
static char	*g_self;

static void	tt_section(const char *title)
{
	printf("\n" TT_BLUE "=== %s ===" TT_RESET "\n", title);
}

static void	tt_report(const char *name, int ok, const char *reason)
{
	if (ok)
	{
		g_pass++;
		printf(TT_GREEN "[PASS]" TT_RESET " %s\n", name);
		return ;
	}
	g_fail++;
	printf(TT_RED "[FAIL]" TT_RESET " %s\n", name);
	if (reason)
		printf("       -> %s\n", reason);
}

static long	tt_now_ms(void)
{
	struct timespec	ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (ts.tv_sec * 1000L + ts.tv_nsec / 1000000L);
}


/* ========================================================================== */
/*                              PARSING TESTS                                 */
/* ========================================================================== */

#define TT_BUF 131072

typedef struct s_tt_res
{
	char	out[TT_BUF];
	char	err[TT_BUF];
	size_t	nout;
	size_t	nerr;
	int		code;
	int		sig;
	int		timeout;
}	t_tt_res;

static t_tt_res	g_res;

static ssize_t	tt_read(int fd, char *buf, size_t *len)
{
	char	junk[4096];
	ssize_t	n;

	if (*len < TT_BUF - 1)
	{
		n = read(fd, buf + *len, TT_BUF - 1 - *len);
		if (n > 0)
			*len += (size_t)n;
		return (n);
	}
	return (read(fd, junk, sizeof(junk)));
}

static void	tt_wait(pid_t pid)
{
	int	status;

	waitpid(pid, &status, 0);
	if (WIFSIGNALED(status))
	{
		g_res.sig = WTERMSIG(status);
		g_res.code = 128 + g_res.sig;
	}
	else
		g_res.code = WEXITSTATUS(status);
}

static void	tt_collect(pid_t pid, int *po, int *pe, int timeout_ms)
{
	struct pollfd	fds[2];
	long			start;
	int				open_fds;
	int				i;

	fds[0].fd = po[0];
	fds[1].fd = pe[0];
	open_fds = 2;
	start = tt_now_ms();
	while (open_fds > 0 && !g_res.timeout)
	{
		if (tt_now_ms() - start > timeout_ms)
			g_res.timeout = 1;
		fds[0].events = POLLIN;
		fds[1].events = POLLIN;
		fds[0].revents = 0;
		fds[1].revents = 0;
		poll(fds, 2, 50);
		i = -1;
		while (++i < 2)
		{
			if (fds[i].fd < 0 || !(fds[i].revents & (POLLIN | POLLHUP | POLLERR)))
				continue ;
			if ((i == 0 && tt_read(fds[0].fd, g_res.out, &g_res.nout) <= 0)
				|| (i == 1 && tt_read(fds[1].fd, g_res.err, &g_res.nerr) <= 0))
			{
				close(fds[i].fd);
				fds[i].fd = -1;
				open_fds--;
			}
		}
	}
	if (g_res.timeout)
		kill(pid, SIGKILL);
	i = -1;
	while (++i < 2)
		if (fds[i].fd >= 0)
			close(fds[i].fd);
}

/* Runs a program, captures its stdout, stderr and exit code in g_res. */
static void	tt_exec(char *const argv[], int timeout_ms)
{
	int		po[2];
	int		pe[2];
	pid_t	pid;

	g_res.nout = 0;
	g_res.nerr = 0;
	g_res.code = 0;
	g_res.sig = 0;
	g_res.timeout = 0;
	g_res.out[0] = '\0';
	g_res.err[0] = '\0';
	if (pipe(po) < 0 || pipe(pe) < 0)
		return ;
	fflush(stdout);
	pid = fork();
	if (pid == 0)
	{
		dup2(po[1], STDOUT_FILENO);
		dup2(pe[1], STDERR_FILENO);
		close(po[0]);
		close(po[1]);
		close(pe[0]);
		close(pe[1]);
		execvp(argv[0], argv);
		_exit(127);
	}
	close(po[1]);
	close(pe[1]);
	tt_collect(pid, po, pe, timeout_ms);
	tt_wait(pid);
	g_res.out[g_res.nout] = '\0';
	g_res.err[g_res.nerr] = '\0';
}

typedef enum e_pkind
{
	P_OK,
	P_ERR,
	P_SILENT,
	P_SECTION
}	t_pkind;

typedef struct s_ptest
{
	const char	*name;
	t_pkind		kind;
	const char	*args[10];
}	t_ptest;

/* Every non-empty line must start with "[bench]" (the --bench output). */
static int	tt_only_bench_lines(const char *s)
{
	while (*s)
	{
		if (strncmp(s, "[bench]", 7) != 0)
			return (0);
		while (*s && *s != '\n')
			s++;
		if (*s == '\n')
			s++;
	}
	return (1);
}

static int	tt_has_bench(const char **args)
{
	int	i;

	i = 0;
	while (args[i])
	{
		if (strcmp(args[i], "--bench") == 0)
			return (1);
		i++;
	}
	return (0);
}

static void	tt_flat(char *dst, size_t len, const char *src)
{
	size_t	i;

	i = 0;
	while (src[i] && i + 1 < len)
	{
		dst[i] = src[i];
		if (src[i] == '\n')
			dst[i] = '|';
		else if (src[i] == '\t')
			dst[i] = ' ';
		i++;
	}
	dst[i] = '\0';
}

static int	tt_judge_common(char *why, size_t len)
{
	if (g_res.timeout)
		snprintf(why, len, "timeout (over 10 s): infinite loop?");
	else if (g_res.sig)
		snprintf(why, len, "crashed: signal %d (%s)", g_res.sig,
			strsignal(g_res.sig));
	else if (g_res.code == 127 && g_res.nout == 0 && g_res.nerr == 0)
		snprintf(why, len, "cannot run ./push_swap");
	else
		return (1);
	return (0);
}

static int	tt_judge(t_pkind kind, const char **args, char *why, size_t len)
{
	char	got[80];

	if (!tt_judge_common(why, len))
		return (0);
	tt_flat(got, sizeof(got), g_res.err);
	if (kind == P_ERR && strcmp(g_res.err, "Error\n") != 0)
		snprintf(why, len, "stderr should be exactly \"Error\\n\", got: '%s'", got);
	else if (kind == P_ERR && g_res.nout != 0)
		snprintf(why, len, "stdout should be empty on error");
	else if (kind == P_ERR && g_res.code == 0)
		snprintf(why, len, "exit code should not be 0");
	else if (kind == P_OK && g_res.nerr != 0
		&& !(tt_has_bench(args) && tt_only_bench_lines(g_res.err)))
		snprintf(why, len, "stderr should be empty, got: '%s'", got);
	else if (kind == P_OK && g_res.code != 0)
		snprintf(why, len, "exit code should be 0, got: %d", g_res.code);
	else if (kind == P_SILENT && (g_res.nout != 0 || g_res.nerr != 0))
		snprintf(why, len, "should print nothing");
	else if (kind == P_SILENT && g_res.code != 0)
		snprintf(why, len, "exit code should be 0, got: %d", g_res.code);
	else
		return (1);
	return (0);
}

/* Runs ./push_swap under valgrind. Returns 1 if valgrind found a problem. */
static int	tt_leaks(const char **args)
{
	char	**av;
	int		n;
	int		i;
	int		leaked;

	n = 0;
	while (args[n])
		n++;
	av = (char **) malloc(sizeof(char *) * (size_t)(n + 8));
	if (!av)
		return (0);
	av[0] = "valgrind";
	av[1] = "-q";
	av[2] = "--leak-check=full";
	av[3] = "--errors-for-leak-kinds=definite,indirect,possible";
	av[4] = "--error-exitcode=42";
	av[5] = "./push_swap";
	i = -1;
	while (++i < n)
		av[6 + i] = (char *)args[i];
	av[6 + n] = NULL;
	tt_exec(av, 60000);
	leaked = (g_res.code == 42);
	free(av);
	return (leaked);
}

static void	tt_ptest(const char *name, t_pkind kind, const char **args)
{
	char	why[256];
	char	**av;
	int		n;
	int		i;

	n = 0;
	while (args[n])
		n++;
	av = (char **) malloc(sizeof(char *) * (size_t)(n + 2));
	if (!av)
		return (tt_report(name, 0, "malloc failed"));
	av[0] = "./push_swap";
	i = -1;
	while (++i < n)
		av[i + 1] = (char *)args[i];
	av[n + 1] = NULL;
	tt_exec(av, 10000);
	free(av);
	if (!tt_judge(kind, args, why, sizeof(why)))
		return (tt_report(name, 0, why));
	if (g_valgrind && tt_leaks(args))
		return (tt_report(name, 0, "memory leak or memory error (valgrind)"));
	tt_report(name, 1, NULL);
}

/* One test case = {name, kind, {arguments...}}. An argument can be "". */
static t_ptest	g_ptests[] = {
	{"No arguments", P_SECTION, {NULL}},
	{"no arguments: print nothing, return 0", P_SILENT, {NULL}},

	{"Valid numbers", P_SECTION, {NULL}},
	{"single number", P_OK, {"42"}},
	{"two numbers", P_OK, {"2", "1"}},
	{"three numbers", P_OK, {"3", "2", "1"}},
	{"already sorted", P_OK, {"1", "2", "3", "4", "5"}},
	{"reverse sorted", P_OK, {"5", "4", "3", "2", "1"}},
	{"zero", P_OK, {"0"}},
	{"negative number", P_OK, {"-5"}},
	{"plus sign", P_OK, {"+5"}},
	{"minus zero", P_OK, {"-0"}},
	{"plus zero", P_OK, {"+0"}},
	{"mixed negative and positive", P_OK, {"-3", "0", "7", "-10", "25"}},
	{"INT_MAX", P_OK, {"2147483647"}},
	{"INT_MIN", P_OK, {"-2147483648"}},
	{"INT_MIN and INT_MAX together", P_OK, {"-2147483648", "2147483647"}},
	{"leading zeros", P_OK, {"007", "-0042"}},
	{"many leading zeros (not an overflow)", P_OK,
		{"0000000000000000000000005"}},
	{"example from the subject", P_OK, {"2", "1", "3", "6", "5", "8"}},
	{"example from the subject (5 numbers)", P_OK,
		{"4", "67", "3", "87", "23"}},

	{"Invalid numbers", P_SECTION, {NULL}},
	{"letters only", P_ERR, {"abc"}},
	{"word in the middle", P_ERR, {"0", "one", "2", "3"}},
	{"digits then letters", P_ERR, {"12abc"}},
	{"letters then digits", P_ERR, {"abc12"}},
	{"empty string", P_ERR, {""}},
	{"empty string between numbers", P_ERR, {"3", "", "1"}},
	{"empty string with a number", P_ERR, {"", "1"}},
	{"plus sign alone", P_ERR, {"+"}},
	{"minus sign alone", P_ERR, {"-"}},
	{"double sign +-", P_ERR, {"+-5"}},
	{"double sign -+", P_ERR, {"-+5"}},
	{"double sign --", P_ERR, {"--5"}},
	{"minus then letters", P_ERR, {"-foo"}},
	{"decimal point", P_ERR, {"1.5"}},
	{"comma", P_ERR, {"1,5"}},
	{"hexadecimal", P_ERR, {"0x10"}},
	{"scientific notation", P_ERR, {"1e5"}},
	{"leading space", P_ERR, {" 5"}},
	{"trailing space", P_ERR, {"5 "}},
	{"tab character", P_ERR, {"5\t"}},
	{"all numbers inside one argument", P_ERR, {"3 2 1"}},
	{"one bad value among good ones", P_ERR, {"1", "2", "3", "x", "5"}},

	{"Overflow", P_SECTION, {NULL}},
	{"INT_MAX + 1", P_ERR, {"2147483648"}},
	{"INT_MIN - 1", P_ERR, {"-2147483649"}},
	{"very big positive", P_ERR, {"99999999999999999999"}},
	{"very big negative", P_ERR, {"-99999999999999999999"}},
	{"bigger than long", P_ERR, {"9999999999999999999999999999"}},
	{"valid numbers then overflow", P_ERR, {"1", "2", "3", "2147483648"}},
	{"overflow then valid numbers", P_ERR, {"2147483648", "1", "2", "3"}},

	{"Duplicates", P_SECTION, {NULL}},
	{"two equal numbers", P_ERR, {"1", "1"}},
	{"duplicate at the end", P_ERR, {"3", "2", "3"}},
	{"duplicate far apart", P_ERR, {"1", "2", "3", "4", "1"}},
	{"duplicate neighbours", P_ERR, {"1", "2", "2", "3"}},
	{"0 and -0", P_ERR, {"0", "-0"}},
	{"5 and +5", P_ERR, {"5", "+5"}},
	{"5 and 05", P_ERR, {"5", "05"}},
	{"-5 and -005", P_ERR, {"-5", "-005"}},
	{"duplicate INT_MIN", P_ERR, {"-2147483648", "-2147483648"}},
	{"duplicate INT_MAX", P_ERR, {"2147483647", "2147483647"}},

	{"Flags", P_SECTION, {NULL}},
	{"--simple before numbers", P_OK, {"--simple", "3", "2", "1"}},
	{"--medium before numbers", P_OK, {"--medium", "3", "2", "1"}},
	{"--complex before numbers", P_OK, {"--complex", "3", "2", "1"}},
	{"--adaptive before numbers", P_OK, {"--adaptive", "3", "2", "1"}},
	{"--bench before numbers", P_OK, {"--bench", "3", "2", "1"}},
	{"flag after numbers", P_OK, {"3", "2", "1", "--simple"}},
	{"flag in the middle", P_OK, {"3", "--medium", "2", "1"}},
	{"strategy flag and --bench", P_OK, {"--bench", "--complex", "3", "2", "1"}},
	{"--bench after strategy flag and numbers", P_OK,
		{"--simple", "3", "2", "1", "--bench"}},
	{"flags with negative numbers", P_OK, {"--simple", "-3", "-2", "-1"}},
	{"only a flag, no numbers", P_OK, {"--bench"}},
	{"two strategy flags are an error", P_ERR,
		{"--simple", "--medium", "3", "2", "1"}},
	{"unknown flag", P_ERR, {"--foo", "1", "2"}},
	{"unknown flag after numbers", P_ERR, {"1", "2", "--foo"}},
	{"just two dashes", P_ERR, {"--"}},
	{"flag in upper case", P_ERR, {"--SIMPLE", "3", "2", "1"}},
	{"flag with a typo", P_ERR, {"--simpel", "3", "2", "1"}},
	{"flag with a value", P_ERR, {"--simple=1", "3", "2", "1"}},
	{"single dash flag", P_ERR, {"-simple", "3", "2", "1"}},
	{"valid flag, but duplicate numbers", P_ERR, {"--simple", "3", "3"}},
	{"valid flag, but a bad number", P_ERR, {"--bench", "3", "x"}},

	{NULL, P_OK, {NULL}}
};

/* 500 numbers (-250 .. 249), with an optional first and last argument. */
static void	tt_big_case(const char *name, t_pkind kind, const char *first,
				const char *last)
{
	char		nums[500][8];
	const char	*args[504];
	int			n;
	int			i;

	n = 0;
	if (first)
		args[n++] = first;
	i = -1;
	while (++i < 500)
	{
		snprintf(nums[i], sizeof(nums[i]), "%d", i - 250);
		args[n++] = nums[i];
	}
	if (last)
		args[n++] = last;
	args[n] = NULL;
	tt_ptest(name, kind, args);
}

static void	tt_parsing(void)
{
	int	i;

	i = 0;
	while (g_ptests[i].name)
	{
		if (g_ptests[i].kind == P_SECTION)
			tt_section(g_ptests[i].name);
		else
			tt_ptest(g_ptests[i].name, g_ptests[i].kind, g_ptests[i].args);
		i++;
	}
	tt_section("Big inputs");
	tt_big_case("500 different numbers", P_OK, NULL, NULL);
	tt_big_case("500 numbers + a duplicate at the end", P_ERR, NULL, "0");
	tt_big_case("a duplicate at the start + 500 numbers", P_ERR, "0", NULL);
	tt_big_case("500 numbers + a bad value", P_ERR, NULL, "abc");
	tt_big_case("500 numbers with --bench", P_OK, "--bench", NULL);
}


/* ========================================================================== */
/*                            OPERATIONS TESTS                                */
/* ========================================================================== */

/* ======================== ADAPT HERE (only this part) ====================== */
/*
** The test calls your 11 operations exactly as declared in push_swap.h:
**   sa(a)   sb(b)   ss(a, b)   pa(a, b)   pb(a, b)
**   ra(a)   rb(b)   rr(a, b)   rra(a)     rrb(b)    rrr(a, b)
** It also needs:
**   int  stack_add_back(t_stack *s, int value);   adds a node at the bottom
**   void stack_free(t_stack *s);                  frees the whole list
** pa(a, b) must move the top of b onto a.
** pb(a, b) must move the top of a onto b.
** If your signatures change, change ONLY the 11 wrappers below.
** If your operations print their name (like "sa"), that is fine: the test
** hides that output.
*/
static void	tt_sa(t_stack *a, t_stack *b)
{
	(void)b;
	sa(a);
}

static void	tt_sb(t_stack *a, t_stack *b)
{
	(void)a;
	sb(b);
}

static void	tt_ss(t_stack *a, t_stack *b)
{
	ss(a, b);
}

static void	tt_pa(t_stack *a, t_stack *b)
{
	pa(a, b);
}

static void	tt_pb(t_stack *a, t_stack *b)
{
	pb(a, b);
}

static void	tt_ra(t_stack *a, t_stack *b)
{
	(void)b;
	ra(a);
}

static void	tt_rb(t_stack *a, t_stack *b)
{
	(void)a;
	rb(b);
}

static void	tt_rr(t_stack *a, t_stack *b)
{
	rr(a, b);
}

static void	tt_rra(t_stack *a, t_stack *b)
{
	(void)b;
	rra(a);
}

static void	tt_rrb(t_stack *a, t_stack *b)
{
	(void)a;
	rrb(b);
}

static void	tt_rrr(t_stack *a, t_stack *b)
{
	rrr(a, b);
}
/* ============================ END OF ADAPT PART =========================== */

typedef void	(*t_ttfn)(t_stack *, t_stack *);

typedef struct s_op
{
	const char	*name;
	t_ttfn		fn;
}	t_ttop;

static const t_ttop	g_ttops[] = {
	{"sa", tt_sa}, {"sb", tt_sb}, {"ss", tt_ss},
	{"pa", tt_pa}, {"pb", tt_pb},
	{"ra", tt_ra}, {"rb", tt_rb}, {"rr", tt_rr},
	{"rra", tt_rra}, {"rrb", tt_rrb}, {"rrr", tt_rrr},
	{NULL, NULL}
};

typedef struct s_case
{
	const char	*name;
	const char	*a;
	const char	*b;
	const char	*ops;
	const char	*exp_a;
	const char	*exp_b;
}	t_ttcase;

/*
** How to read a case. Stacks are written TOP FIRST, numbers separated by
** one space, "" means empty.
**   {name, start a, start b, operations to tt_run, expected a, expected b}
*/
static const t_ttcase	g_ttcases[] = {
	/* ---------- sa, sb, ss ---------- */
	{"sa: 3 nodes", "1 2 3", "", "sa", "2 1 3", ""},
	{"sa: 2 nodes", "1 2", "", "sa", "2 1", ""},
	{"sa: 1 node does nothing", "1", "", "sa", "1", ""},
	{"sa: empty does nothing", "", "", "sa", "", ""},
	{"sa: does not touch b", "1 2 3", "4 5 6", "sa", "2 1 3", "4 5 6"},
	{"sb: 3 nodes", "", "1 2 3", "sb", "", "2 1 3"},
	{"sb: 2 nodes", "", "1 2", "sb", "", "2 1"},
	{"sb: 1 node does nothing", "", "1", "sb", "", "1"},
	{"sb: empty does nothing", "", "", "sb", "", ""},
	{"sb: does not touch a", "1 2 3", "4 5 6", "sb", "1 2 3", "5 4 6"},
	{"ss: both 3 nodes", "1 2 3", "4 5 6", "ss", "2 1 3", "5 4 6"},
	{"ss: b has 1 node", "1 2 3", "4", "ss", "2 1 3", "4"},
	{"ss: both empty", "", "", "ss", "", ""},
	{"sa twice = original", "1 2 3", "", "sa sa", "1 2 3", ""},

	/* ---------- pb ---------- */
	{"pb: one", "1 2 3", "", "pb", "2 3", "1"},
	{"pb: two (order in b)", "1 2 3", "", "pb pb", "3", "2 1"},
	{"pb: all three", "1 2 3", "", "pb pb pb", "", "3 2 1"},
	{"pb: a empty does nothing", "", "7", "pb", "", "7"},
	{"pb: both empty", "", "", "pb", "", ""},
	{"pb: on top of a non-empty b", "1 2", "3 4", "pb", "2", "1 3 4"},
	{"pb: last node of a", "1", "", "pb", "", "1"},

	/* ---------- pa ---------- */
	{"pa: one", "", "1 2 3", "pa", "1", "2 3"},
	{"pa: two (order in a)", "", "1 2 3", "pa pa", "2 1", "3"},
	{"pa: all three", "", "1 2 3", "pa pa pa", "3 2 1", ""},
	{"pa: b empty does nothing", "1 2", "", "pa", "1 2", ""},
	{"pa: on top of a non-empty a", "1 2", "3 4", "pa", "3 1 2", "4"},
	{"pb then pa = original", "1 2 3", "", "pb pa", "1 2 3", ""},
	{"pa then pb = original", "1 2", "3 4", "pa pb", "1 2", "3 4"},

	/* ---------- ra, rb, rr ---------- */
	{"ra: 3 nodes", "1 2 3", "", "ra", "2 3 1", ""},
	{"ra: 2 nodes", "1 2", "", "ra", "2 1", ""},
	{"ra: 1 node does nothing", "1", "", "ra", "1", ""},
	{"ra: empty does nothing", "", "", "ra", "", ""},
	{"ra: 5 nodes", "1 2 3 4 5", "", "ra", "2 3 4 5 1", ""},
	{"ra: does not touch b", "1 2 3", "4 5 6", "ra", "2 3 1", "4 5 6"},
	{"ra x size = original", "1 2 3 4", "", "ra ra ra ra", "1 2 3 4", ""},
	{"rb: 3 nodes", "", "1 2 3", "rb", "", "2 3 1"},
	{"rb: 2 nodes", "", "1 2", "rb", "", "2 1"},
	{"rb: 1 node does nothing", "", "1", "rb", "", "1"},
	{"rb: empty does nothing", "", "", "rb", "", ""},
	{"rb: does not touch a", "1 2 3", "4 5 6", "rb", "1 2 3", "5 6 4"},
	{"rr: both 3 nodes", "1 2 3", "4 5 6", "rr", "2 3 1", "5 6 4"},
	{"rr: b has 1 node", "1 2 3", "4", "rr", "2 3 1", "4"},
	{"rr: b empty", "1 2 3", "", "rr", "2 3 1", ""},
	{"rr: both 2 nodes", "1 2", "3 4", "rr", "2 1", "4 3"},

	/* ---------- rra, rrb, rrr ---------- */
	{"rra: 3 nodes", "1 2 3", "", "rra", "3 1 2", ""},
	{"rra: 2 nodes", "1 2", "", "rra", "2 1", ""},
	{"rra: 1 node does nothing", "1", "", "rra", "1", ""},
	{"rra: empty does nothing", "", "", "rra", "", ""},
	{"rra: 5 nodes", "1 2 3 4 5", "", "rra", "5 1 2 3 4", ""},
	{"rra: does not touch b", "1 2 3", "4 5 6", "rra", "3 1 2", "4 5 6"},
	{"rra x size = original", "1 2 3 4", "", "rra rra rra rra", "1 2 3 4", ""},
	{"rrb: 3 nodes", "", "1 2 3", "rrb", "", "3 1 2"},
	{"rrb: 2 nodes", "", "1 2", "rrb", "", "2 1"},
	{"rrb: 1 node does nothing", "", "1", "rrb", "", "1"},
	{"rrb: empty does nothing", "", "", "rrb", "", ""},
	{"rrb: does not touch a", "1 2 3", "4 5 6", "rrb", "1 2 3", "6 4 5"},
	{"rrr: both 3 nodes", "1 2 3", "4 5 6", "rrr", "3 1 2", "6 4 5"},
	{"rrr: b has 1 node", "1 2 3", "4", "rrr", "3 1 2", "4"},
	{"rrr: b empty", "1 2 3", "", "rrr", "3 1 2", ""},
	{"rrr: both 2 nodes", "1 2", "3 4", "rrr", "2 1", "4 3"},

	/* ---------- combinations ---------- */
	{"ra then rra = original", "1 2 3 4", "", "ra rra", "1 2 3 4", ""},
	{"rra then ra = original", "1 2 3 4", "", "rra ra", "1 2 3 4", ""},
	{"rr then rrr = original", "1 2 3", "4 5 6", "rr rrr", "1 2 3", "4 5 6"},
	{"ss twice = original", "1 2 3", "4 5 6", "ss ss", "1 2 3", "4 5 6"},
	{"ra then sa", "1 2 3", "", "ra sa", "3 2 1", ""},
	{"pb then ra", "1 2 3 4", "", "pb ra", "3 4 2", "1"},
	{"pb pb then rb", "1 2 3 4", "", "pb pb rb", "3 4", "1 2"},
	{"pb pb pb then rrb", "1 2 3 4", "", "pb pb pb rrb", "4", "1 3 2"},

	/* ---------- negative numbers and limits ---------- */
	{"negative numbers: sa", "-1 -2 3", "", "sa", "-2 -1 3", ""},
	{"negative numbers: ra", "-5 0 5", "", "ra", "0 5 -5", ""},
	{"INT_MIN and INT_MAX: sa", "-2147483648 2147483647", "", "sa",
		"2147483647 -2147483648", ""},

	/* ---------- examples from the subject ---------- */
	{"subject (section VI.4): sa", "2 1 3 6 5 8", "", "sa",
		"1 2 3 6 5 8", ""},
	{"subject (section VI.4): sa pb pb pb", "2 1 3 6 5 8", "",
		"sa pb pb pb", "6 5 8", "3 2 1"},
	{"subject (section VI.4): ... rr", "2 1 3 6 5 8", "",
		"sa pb pb pb rr", "5 8 6", "2 1 3"},
	{"subject (section VI.4): ... rrr", "2 1 3 6 5 8", "",
		"sa pb pb pb rr rrr", "6 5 8", "3 2 1"},
	{"subject (section VI.4): ... sa", "2 1 3 6 5 8", "",
		"sa pb pb pb rr rrr sa", "5 6 8", "3 2 1"},
	{"subject (section VI.4): ... pa pa pa", "2 1 3 6 5 8", "",
		"sa pb pb pb rr rrr sa pa pa pa", "1 2 3 5 6 8", ""},
	{"subject: push_swap 2 1 3 6 5 8", "2 1 3 6 5 8", "",
		"ra pb rra pb pb ra pb ra pb pb pa pa pa pa pa pa",
		"1 2 3 5 6 8", ""},
	{"subject: push_swap --simple 5 4 3 2 1", "5 4 3 2 1", "",
		"rra pb rra pb rra pb ra pb pb pa pa pa pa pa",
		"1 2 3 4 5", ""},
	{"subject: checker example (OK)", "3 2 1 0", "",
		"rra pb sa rra pa", "0 1 2 3", ""},
	{"subject: checker example (KO)", "3 2 1 0", "",
		"sa rra pb", "2 3 1", "0"},
	{NULL, NULL, NULL, NULL, NULL, NULL}
};

static int	tt_apply(const char *name, t_stack *a, t_stack *b)
{
	int	i;

	i = 0;
	while (g_ttops[i].name)
	{
		if (strcmp(g_ttops[i].name, name) == 0)
		{
			g_ttops[i].fn(a, b);
			return (1);
		}
		i++;
	}
	return (0);
}

static char	g_ttbad[16];

static int	tt_run(const char *ops, t_stack *a, t_stack *b)
{
	char	tok[16];
	int		i;
	int		j;
	int		ok;

	ok = 1;
	i = 0;
	while (ops[i])
	{
		while (ops[i] == ' ')
			i++;
		j = 0;
		while (ops[i] && ops[i] != ' ' && j < 15)
			tok[j++] = ops[i++];
		tok[j] = '\0';
		if (j > 0 && !tt_apply(tok, a, b))
		{
			snprintf(g_ttbad, sizeof(g_ttbad), "%s", tok);
			ok = 0;
		}
	}
	return (ok);
}

/* Runs the operations with stdout hidden, in case they print their names. */
static int	tt_run_quiet(const char *ops, t_stack *a, t_stack *b)
{
	int	saved;
	int	devnull;
	int	ok;

	fflush(stdout);
	saved = dup(STDOUT_FILENO);
	devnull = open("/dev/null", O_WRONLY);
	if (saved < 0 || devnull < 0)
	{
		if (saved >= 0)
			close(saved);
		if (devnull >= 0)
			close(devnull);
		return (tt_run(ops, a, b));
	}
	dup2(devnull, STDOUT_FILENO);
	close(devnull);
	ok = tt_run(ops, a, b);
	fflush(stdout);
	dup2(saved, STDOUT_FILENO);
	close(saved);
	return (ok);
}

/* Fills a stack from a text like "1 2 3" (the first number is the top). */
static int	tt_load(t_stack *s, const char *str)
{
	char	*end;
	long	v;

	s->top = NULL;
	s->size = 0;
	while (*str)
	{
		v = strtol(str, &end, 10);
		if (end == str)
		{
			str++;
			continue ;
		}
		if (!stack_add_back(s, (int)v))
			return (0);
		str = end;
	}
	return (1);
}

/* Writes the stack as text "1 2 3". Returns 0 if the list has a loop. */
static int	tt_to_str(t_stack *s, char *buf, size_t len, int *count)
{
	t_node	*cur;
	size_t	used;

	cur = s->top;
	used = 0;
	*count = 0;
	buf[0] = '\0';
	while (cur && *count < 1000 && used + 16 < len)
	{
		used += (size_t)snprintf(buf + used, len - used, "%s%d",
				*count ? " " : "", cur->value);
		cur = cur->next;
		(*count)++;
	}
	return (cur == NULL);
}

/* Returns 1 = correct, 0 = wrong, -1 = broken list (loop). */
static int	tt_check_stack(t_stack *s, const char *expected, char *got)
{
	char	tmp[4096];
	int		count;

	if (!tt_to_str(s, got, 4096, &count))
	{
		snprintf(got, 4096, "(loop in the list, or list too long)");
		return (-1);
	}
	if (count != s->size)
	{
		snprintf(tmp, sizeof(tmp), "%s", got);
		snprintf(got, 4096, "%.4000s   <- size field = %d, but %d nodes",
			tmp, s->size, count);
		return (0);
	}
	return (strcmp(got, expected) == 0);
}

static void	tt_run_case(const t_ttcase *c)
{
	t_stack	a;
	t_stack	b;
	char	got_a[4096];
	char	got_b[4096];
	int		ok_run;
	int		ok_a;
	int		ok_b;

	tt_load(&a, c->a);
	tt_load(&b, c->b);
	ok_run = tt_run_quiet(c->ops, &a, &b);
	ok_a = tt_check_stack(&a, c->exp_a, got_a);
	ok_b = tt_check_stack(&b, c->exp_b, got_b);
	if (ok_run && ok_a == 1 && ok_b == 1)
	{
		g_pass++;
		printf(TT_GREEN "[PASS]" TT_RESET " %s\n", c->name);
	}
	else
	{
		g_fail++;
		printf(TT_RED "[FAIL]" TT_RESET " %s\n", c->name);
		printf("       start: a=[%s]  b=[%s]\n", c->a, c->b);
		printf("       ops:   %s\n", c->ops);
		if (!ok_run)
			printf("       unknown operation '%s'\n", g_ttbad);
		printf("       a: expected [%s]  got [%s]\n", c->exp_a, got_a);
		printf("       b: expected [%s]  got [%s]\n", c->exp_b, got_b);
	}
	if (ok_a != -1 && ok_b != -1)
	{
		stack_free(&a);
		stack_free(&b);
	}
}


static void	tt_ops(void)
{
	char	*av[9];
	int		i;

	tt_section("Operations: sa sb ss pa pb ra rb rr rra rrb rrr");
	i = 0;
	while (g_ttcases[i].name)
	{
		tt_run_case(&g_ttcases[i]);
		i++;
	}
	if (!g_valgrind)
		return ;
	av[0] = "valgrind";
	av[1] = "-q";
	av[2] = "--leak-check=full";
	av[3] = "--errors-for-leak-kinds=definite,indirect,possible";
	av[4] = "--error-exitcode=42";
	av[5] = g_self;
	av[6] = "ops";
	av[7] = "--fast";
	av[8] = NULL;
	tt_exec(av, 120000);
	if (g_res.code == 42)
		tt_report("operations: no leaks or memory errors (valgrind)", 0,
			"run: valgrind --leak-check=full ./test_all ops --fast");
	else
		tt_report("operations: no leaks or memory errors (valgrind)", 1, NULL);
}

static int	tt_usage(void)
{
	printf("usage: ./test_all [parsing] [ops] [--fast]\n");
	return (2);
}

int	main(int argc, char **argv)
{
	int		i;
	int		sel_p;
	int		sel_o;
	int		fast;
	long	start;

	setvbuf(stdout, NULL, _IOLBF, 0);
	g_self = argv[0];
	sel_p = 0;
	sel_o = 0;
	fast = 0;
	i = 0;
	while (++i < argc)
	{
		if (strcmp(argv[i], "parsing") == 0)
			sel_p = 1;
		else if (strcmp(argv[i], "ops") == 0)
			sel_o = 1;
		else if (strcmp(argv[i], "--fast") == 0)
			fast = 1;
		else
			return (tt_usage());
	}
	if (!sel_p && !sel_o)
	{
		sel_p = 1;
		sel_o = 1;
	}
	g_valgrind = !fast && system("command -v valgrind > /dev/null 2>&1") == 0;
	if (!fast && !g_valgrind)
		printf("(valgrind not found: leak checks are skipped)\n");
	start = tt_now_ms();
	if (sel_p && access("./push_swap", X_OK) != 0)
	{
		printf(TT_RED "Cannot find ./push_swap. Run 'make' first." TT_RESET "\n");
		g_fail++;
	}
	else if (sel_p)
		tt_parsing();
	if (sel_o)
		tt_ops();
	printf("\n---------------------------------\n");
	printf("Passed: " TT_GREEN "%d" TT_RESET "   Failed: " TT_RED "%d" TT_RESET
		"   Time: %.2f s\n", g_pass, g_fail, (double)(tt_now_ms() - start) / 1000.0);
	printf("---------------------------------\n");
	return (g_fail != 0);
}
