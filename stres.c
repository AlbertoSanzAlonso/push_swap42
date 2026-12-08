/*
** stress.c - tester "para que explote" de push_swap
**
** Compilar:  cc -Wall -Wextra -Werror stress.c -o stress
** Usar:      ./stress ./push_swap [--quick | --full] [--valgrind] [--seed N]
**
**   (sin opcion)  prueba normal (~1-2 min)
**   --quick       version rapida
**   --full        todo: permutaciones hasta n=7, listas de 5000 numeros...
**   --valgrind    solo casos pequenos pero bajo valgrind (leaks/errores)
**   --seed N      repetir una ejecucion con la misma semilla
**
** Que intenta romper:
**   - sin argumentos / solo flags
**   - errores: formatos raros, overflow, duplicados (+1 y 1, 0 y -0...)
**   - formatos validos raros: +5, 0007, "3 2 1", args mezclados, espacios...
**   - TODAS las permutaciones de n=1..6 con cada estrategia
**   - listas aleatorias, ordenadas, inversas, casi ordenadas, rotadas,
**     con extremos de int, negativas, picos y bloques, de 7 a 2000 numeros
**   - crashes (señales), timeouts, salida con formato incorrecto
**   - coherencia de --bench (desorden real, contadores, nombres)
**   - determinismo (misma entrada -> misma salida)
**   - rendimiento 100 / 500 contra la tabla del subject
*/

#define _POSIX_C_SOURCE 200809L
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#define GRN "\033[32m"
#define RED "\033[31m"
#define YEL "\033[33m"
#define RST "\033[0m"

#define VG "valgrind -q --leak-check=full --show-leak-kinds=all " \
	"--errors-for-leak-kinds=all --error-exitcode=42 "

static const char	*g_bin = "./push_swap";
static int			g_pass;
static int			g_fail;
static int			g_warn;
static int			g_quick;
static int			g_full;
static int			g_vg;
static char			g_out[64];
static char			g_err[64];

static const char	*g_ops[11] = {"sa", "sb", "ss", "pa", "pb", "ra", "rb",
	"rr", "rra", "rrb", "rrr"};
static const char	*g_flags[5] = {"", "--simple", "--medium", "--complex",
	"--adaptive"};

/* ------------------------------------------------------------------ */
/*  ejecutar el programa                                               */
/* ------------------------------------------------------------------ */

typedef struct s_res
{
	char	*out;
	char	*err;
	int		code;
}	t_res;

static char	*slurp(const char *path)
{
	FILE	*f;
	char	*buf;
	long	len;

	f = fopen(path, "rb");
	if (!f)
		return (strdup(""));
	fseek(f, 0, SEEK_END);
	len = ftell(f);
	fseek(f, 0, SEEK_SET);
	buf = malloc(len + 1);
	len = fread(buf, 1, len, f);
	buf[len] = '\0';
	fclose(f);
	return (buf);
}

static void	sb_add(char **buf, size_t *len, size_t *cap, const char *s)
{
	size_t	l;

	l = strlen(s);
	while (*len + l + 1 > *cap)
	{
		*cap *= 2;
		*buf = realloc(*buf, *cap);
	}
	memcpy(*buf + *len, s, l + 1);
	*len += l;
}

static void	sb_quoted(char **buf, size_t *len, size_t *cap, const char *s)
{
	char	one[2];

	sb_add(buf, len, cap, " '");
	one[1] = '\0';
	while (*s)
	{
		if (*s == '\'')
			sb_add(buf, len, cap, "'\\''");
		else
		{
			one[0] = *s;
			sb_add(buf, len, cap, one);
		}
		s++;
	}
	sb_add(buf, len, cap, "'");
}

static char	*build_cmd(char **args, int n, int vg, int redirect)
{
	char	*buf;
	size_t	len;
	size_t	cap;
	int		i;

	cap = 4096;
	len = 0;
	buf = malloc(cap);
	buf[0] = '\0';
	if (redirect)
		sb_add(&buf, &len, &cap, "timeout 60 ");
	if (vg)
		sb_add(&buf, &len, &cap, VG);
	sb_add(&buf, &len, &cap, g_bin);
	for (i = 0; i < n; i++)
		sb_quoted(&buf, &len, &cap, args[i]);
	if (redirect)
	{
		sb_add(&buf, &len, &cap, " >");
		sb_add(&buf, &len, &cap, g_out);
		sb_add(&buf, &len, &cap, " 2>");
		sb_add(&buf, &len, &cap, g_err);
	}
	return (buf);
}

static t_res	run(char **args, int n)
{
	t_res	r;
	char	*cmd;
	int		st;

	cmd = build_cmd(args, n, g_vg, 1);
	st = system(cmd);
	free(cmd);
	if (WIFEXITED(st))
		r.code = WEXITSTATUS(st);
	else
		r.code = 128 + WTERMSIG(st);
	r.out = slurp(g_out);
	r.err = slurp(g_err);
	return (r);
}

static void	free_res(t_res *r)
{
	free(r->out);
	free(r->err);
}

/* ------------------------------------------------------------------ */
/*  informes                                                           */
/* ------------------------------------------------------------------ */

static void	save_repro(char **args, int n)
{
	static int	count;
	char		name[64];
	char		*cmd;
	FILE		*f;

	if (count >= 15)
		return ;
	snprintf(name, sizeof(name), "stress_fail_%d.sh", ++count);
	cmd = build_cmd(args, n, 0, 0);
	f = fopen(name, "w");
	if (f)
	{
		fprintf(f, "#!/bin/sh\n%s\n", cmd);
		fclose(f);
		printf("        -> reproducir: sh %s\n", name);
	}
	free(cmd);
}

static void	report(int ok, const char *name, const char *detail,
	char **args, int n)
{
	if (ok)
	{
		g_pass++;
		return ;
	}
	g_fail++;
	if (g_fail <= 40)
		printf(RED "[FAIL]" RST " %s: %s\n", name, detail);
	if (g_fail <= 40 && args)
		save_repro(args, n);
}

static void	section(const char *s)
{
	printf("\n-- %s --\n", s);
	fflush(stdout);
}

/* ------------------------------------------------------------------ */
/*  simulador / checker                                                */
/* ------------------------------------------------------------------ */

static void	rot(int *s, int n)
{
	int	t;

	if (n < 2)
		return ;
	t = s[0];
	memmove(s, s + 1, (n - 1) * sizeof(int));
	s[n - 1] = t;
}

static void	rrot(int *s, int n)
{
	int	t;

	if (n < 2)
		return ;
	t = s[n - 1];
	memmove(s + 1, s, (n - 1) * sizeof(int));
	s[0] = t;
}

static void	swp(int *s, int n)
{
	int	t;

	if (n < 2)
		return ;
	t = s[0];
	s[0] = s[1];
	s[1] = t;
}

static void	pushs(int *from, int *nf, int *to, int *nt)
{
	if (!*nf)
		return ;
	memmove(to + 1, to, *nt * sizeof(int));
	to[0] = from[0];
	(*nt)++;
	memmove(from, from + 1, (*nf - 1) * sizeof(int));
	(*nf)--;
}

static void	do_op(int op, int *a, int *na, int *b, int *nb)
{
	if (op == 0 || op == 2)
		swp(a, *na);
	if (op == 1 || op == 2)
		swp(b, *nb);
	if (op == 3)
		pushs(b, nb, a, na);
	if (op == 4)
		pushs(a, na, b, nb);
	if (op == 5 || op == 7)
		rot(a, *na);
	if (op == 6 || op == 7)
		rot(b, *nb);
	if (op == 8 || op == 10)
		rrot(a, *na);
	if (op == 9 || op == 10)
		rrot(b, *nb);
}

/* 0 = ok. Si falla, escribe el motivo en msg */
static int	check_out(const int *vals, int n, const char *out, long *cnt,
	char *msg)
{
	int			*a;
	int			*b;
	int			na;
	int			nb;
	char		line[64];
	const char	*p;
	const char	*nl;
	int			op;
	int			i;

	a = malloc((n + 1) * sizeof(int));
	b = malloc((n + 1) * sizeof(int));
	memcpy(a, vals, n * sizeof(int));
	na = n;
	nb = 0;
	memset(cnt, 0, 11 * sizeof(long));
	p = out;
	while (*p)
	{
		nl = strchr(p, '\n');
		if (!nl || nl - p >= 60)
		{
			snprintf(msg, 200, "salida sin '\\n' final o linea enorme");
			return (free(a), free(b), 1);
		}
		memcpy(line, p, nl - p);
		line[nl - p] = '\0';
		for (op = 0; op < 11 && strcmp(line, g_ops[op]); op++)
			;
		if (op == 11)
		{
			snprintf(msg, 200, "operacion invalida: \"%s\"", line);
			return (free(a), free(b), 1);
		}
		do_op(op, a, &na, b, &nb);
		cnt[op]++;
		p = nl + 1;
	}
	for (i = 0; i + 1 < na; i++)
		if (a[i] > a[i + 1])
			break ;
	if (nb != 0 || i + 1 < na)
	{
		snprintf(msg, 200, "NO queda ordenado (b=%d elems, a %s)", nb,
			i + 1 < na ? "desordenado" : "ordenado");
		return (free(a), free(b), 1);
	}
	return (free(a), free(b), 0);
}

static long	total(const long *cnt)
{
	long	t;
	int		i;

	t = 0;
	for (i = 0; i < 11; i++)
		t += cnt[i];
	return (t);
}

/* ------------------------------------------------------------------ */
/*  generadores                                                        */
/* ------------------------------------------------------------------ */

static void	shuffle(int *v, int n)
{
	int	i;
	int	j;
	int	t;

	for (i = n - 1; i > 0; i--)
	{
		j = rand() % (i + 1);
		t = v[i];
		v[i] = v[j];
		v[j] = t;
	}
}

#define NDIST 9
static const char	*g_dist[NDIST] = {"aleatoria", "ordenada", "inversa",
	"casi ordenada", "rotada", "extremos int", "pico", "bloques inv.",
	"negativas"};

static void	gen(int dist, int *v, int n)
{
	int	i;
	int	k;
	int	t;
	int	b;

	for (i = 0; i < n; i++)
		v[i] = (i - n / 2) * 7;
	if (dist == 0)
		shuffle(v, n);
	if (dist == 2)
		for (i = 0; i < n; i++)
			v[i] = (n / 2 - i) * 7;
	if (dist == 3)
		for (k = 0; k < n / 10 + 1; k++)
		{
			i = rand() % n;
			b = rand() % n;
			t = v[i];
			v[i] = v[b];
			v[b] = t;
		}
	if (dist == 4)
	{
		k = 1 + rand() % (n > 1 ? n - 1 : 1);
		for (i = 0; i < k; i++)
			rot(v, n);
	}
	if (dist == 5)
	{
		for (i = 0; i < n; i++)
			v[i] = (int)(INT_MIN + (long)i * (4294967295L / (n > 1 ? n - 1 : 1)));
		if (n > 1)
			v[n - 1] = INT_MAX;
		shuffle(v, n);
	}
	if (dist == 6)
	{
		int	*w = malloc(n * sizeof(int));

		for (i = 0; i < n; i++)
			w[i] = (i - n / 2) * 7;
		k = 0;
		for (i = 0; i < n; i += 2)
			v[k++] = w[i];
		for (i = (n - 1) | 1; i >= 1; i -= 2)
			if (i < n)
				v[k++] = w[i];
		free(w);
	}
	if (dist == 7)
	{
		int	*w = malloc(n * sizeof(int));
		int	nb;

		b = n / 5 > 2 ? n / 5 : 2;
		nb = (n + b - 1) / b;
		k = 0;
		for (t = nb - 1; t >= 0; t--)
			for (i = t * b; i < (t + 1) * b && i < n; i++)
				w[k++] = (i - n / 2) * 7;
		memcpy(v, w, n * sizeof(int));
		free(w);
	}
	if (dist == 8)
	{
		for (i = 0; i < n; i++)
			v[i] = -1000 - i * 5;
		shuffle(v, n);
	}
}

static void	fmt_num(char *dst, int v, int style)
{
	long	x;
	int		neg;
	int		pad;
	int		plus;

	x = v;
	neg = x < 0;
	if (neg)
		x = -x;
	pad = 0;
	plus = 0;
	if (style == 3 && rand() % 3 == 0)
		pad = rand() % 12;
	if (style == 3 && !neg && rand() % 3 == 0)
		plus = 1;
	snprintf(dst, 48, "%s%0*ld", neg ? "-" : (plus ? "+" : ""), pad, x);
}

/* style 0: un arg por numero | 1: todo en un string | 2: grupos
** 3: formatos raros (+, ceros a la izquierda) */
static char	**build_args(const char *flag, const int *v, int n, int style,
	int *nargs)
{
	char	**args;
	char	tok[64];
	char	*grp;
	int		i;
	int		k;
	int		left;

	args = malloc((n + 4) * sizeof(char *));
	k = 0;
	if (*flag)
		args[k++] = strdup(flag);
	grp = malloc(n * 56 + 8);
	grp[0] = '\0';
	left = 0;
	for (i = 0; i < n; i++)
	{
		fmt_num(tok, v[i], style);
		if (style == 0 || style == 3)
			args[k++] = strdup(tok);
		else
		{
			if (left > 0 || grp[0])
				strcat(grp, rand() % 4 ? " " : "   ");
			strcat(grp, tok);
			left++;
			if (style == 2 && (rand() % 4 == 0 || i == n - 1))
			{
				args[k++] = strdup(grp);
				grp[0] = '\0';
				left = 0;
			}
		}
	}
	if (style == 1 || (style == 2 && grp[0]))
		args[k++] = strdup(grp);
	free(grp);
	*nargs = k;
	return (args);
}

static void	free_args(char **args, int n)
{
	int	i;

	for (i = 0; i < n; i++)
		free(args[i]);
	free(args);
}

/* ------------------------------------------------------------------ */
/*  un caso de ordenacion completo                                     */
/* ------------------------------------------------------------------ */

static long	sort_case(const char *label, const char *flag, const int *v,
	int n, int style, int expect_zero)
{
	char	**args;
	int		na;
	t_res	r;
	long	cnt[11];
	char	msg[256];
	char	name[160];
	long	ops;

	args = build_args(flag, v, n, style, &na);
	r = run(args, na);
	snprintf(name, sizeof(name), "%s [%s] n=%d", label,
		*flag ? flag : "(default)", n);
	ops = -1;
	if (r.code >= 124)
		snprintf(msg, sizeof(msg), "CRASH/TIMEOUT (codigo %d)", r.code);
	else if (g_vg && r.code == 42)
		snprintf(msg, sizeof(msg), "valgrind: leak o error de memoria\n%.200s",
			r.err);
	else if (r.err[0])
		snprintf(msg, sizeof(msg), "stderr no vacio: \"%.60s\"", r.err);
	else if (check_out(v, n, r.out, cnt, msg))
		;
	else if (expect_zero && total(cnt) != 0)
		snprintf(msg, sizeof(msg), "ya estaba ordenada y imprime %ld ops",
			total(cnt));
	else
	{
		ops = total(cnt);
		msg[0] = '\0';
	}
	report(ops >= 0, name, msg, args, na);
	free_res(&r);
	free_args(args, na);
	return (ops);
}

/* ------------------------------------------------------------------ */
/*  tests                                                              */
/* ------------------------------------------------------------------ */

/* "a|b|<empty>" -> argumentos */
static char	**split_spec(const char *spec, int *n)
{
	char	**args;
	char	*copy;
	char	*tok;
	char	*save;
	int		k;

	args = malloc(32 * sizeof(char *));
	copy = strdup(spec);
	k = 0;
	tok = copy;
	while (1)
	{
		save = strchr(tok, '|');
		if (save)
			*save = '\0';
		args[k++] = strdup(!strcmp(tok, "<empty>") ? "" : tok);
		if (!save)
			break ;
		tok = save + 1;
	}
	free(copy);
	*n = k;
	return (args);
}

static void	test_no_args(void)
{
	t_res	r;
	int		i;
	char	*one[2];

	r = run(NULL, 0);
	report(r.code < 124 && !r.out[0] && !r.err[0],
		"sin argumentos -> no imprime nada", "imprime algo o crashea", NULL, 0);
	free_res(&r);
	for (i = 0; i < 5; i++)
	{
		if (!g_flags[i][0])
			continue ;
		one[0] = (char *)g_flags[i];
		r = run(one, 1);
		report(r.code < 124 && !r.out[0] && !r.err[0],
			"solo un flag, sin numeros -> nada", g_flags[i], one, 1);
		free_res(&r);
	}
	one[0] = "--bench";
	one[1] = "--simple";
	r = run(one, 2);
	report(r.code < 124 && !r.out[0], "--bench --simple sin numeros -> nada",
		"imprime ops o crashea", one, 2);
	free_res(&r);
}

static const char	*g_bad[] = {"a", "1a", "a1", "-", "+", "--", "-+5", "+-5",
	"5-", "1.5", "1,5", "0x10", "2147483648", "-2147483649",
	"99999999999999999999", "-99999999999999999999", "1|1", "1|+1", "0|-0",
	"0|+0", "007|7", "3|2|3", "1|2|3|2", "<empty>", "<empty>|1", "1|<empty>",
	"1| |2", "1 2 3 3", "1 2 x", "- 5", "1 -", "--simple|3|3", "--bench|a",
	"--unknown|1|2", "--adaptive|0|one|2|3", "--simple|3|2|3",
	"--medium|1|2147483648", "--|1|2", "--5|1", "2147483647|2147483648",
	"-2147483648|-2147483649", "00000000000000000000000000002147483648",
	"1|2|3|4|5|6|7|8|9|10|x", NULL};

static void	test_errors(void)
{
	int		i;
	int		n;
	char	**args;
	t_res	r;
	char	name[160];

	for (i = 0; g_bad[i]; i++)
	{
		args = split_spec(g_bad[i], &n);
		r = run(args, n);
		snprintf(name, sizeof(name), "error esperado: %s", g_bad[i]);
		if (r.code >= 124)
			report(0, name, "CRASH/TIMEOUT", args, n);
		else if (g_vg && r.code == 42)
			report(0, name, "valgrind: leak o error de memoria", args, n);
		else if (strcmp(r.err, "Error\n"))
			report(0, name, "stderr deberia ser exactamente \"Error\\n\"",
				args, n);
		else if (r.out[0])
			report(0, name, "stdout deberia estar vacio", args, n);
		else
			report(1, name, "", args, n);
		free_res(&r);
		free_args(args, n);
	}
}

static const char	*g_good[] = {"3|2|1", "+3|-2|0", "007|3|-0|1", "3 2 1",
	"3 2|1", "  3   2  1 ", "2147483647|-2147483648|0",
	"-2147483648|2147483647", "0000000000000000000000000000000002|1",
	"+2147483647|-2147483648", "5|4|3|2|1", "1|2|3", "--bench|3|2|1",
	"--simple|2|1", "--complex|3 1 2", "--medium|--bench|9 8 7|6",
	"--adaptive|5 1 4 2 3", "-1|-2|-3", "0|1", "1|0", "42", "-5|5|-4 6",
	NULL};

static void	test_formats(void)
{
	int		i;
	int		n;
	int		nv;
	int		j;
	char	**args;
	int		vals[64];
	char	*tok;
	char	*cp;
	t_res	r;
	long	cnt[11];
	char	msg[256];
	char	name[160];

	for (i = 0; g_good[i]; i++)
	{
		args = split_spec(g_good[i], &n);
		nv = 0;
		for (j = 0; j < n; j++)
		{
			if (!strncmp(args[j], "--", 2))
				continue ;
			cp = strdup(args[j]);
			for (tok = strtok(cp, " "); tok; tok = strtok(NULL, " "))
				vals[nv++] = (int)strtol(tok, NULL, 10);
			free(cp);
		}
		r = run(args, n);
		snprintf(name, sizeof(name), "formato valido: %s", g_good[i]);
		if (r.code >= 124)
			report(0, name, "CRASH/TIMEOUT", args, n);
		else if (strstr(r.err, "Error"))
			report(0, name, "dice Error pero la entrada es valida", args, n);
		else if (check_out(vals, nv, r.out, cnt, msg))
			report(0, name, msg, args, n);
		else
			report(1, name, "", args, n);
		free_res(&r);
		free_args(args, n);
	}
}

static int	next_perm(int *p, int n)
{
	int	i;
	int	j;
	int	t;

	i = n - 2;
	while (i >= 0 && p[i] >= p[i + 1])
		i--;
	if (i < 0)
		return (0);
	j = n - 1;
	while (p[j] <= p[i])
		j--;
	t = p[i];
	p[i] = p[j];
	p[j] = t;
	for (j = n - 1, i++; i < j; i++, j--)
	{
		t = p[i];
		p[i] = p[j];
		p[j] = t;
	}
	return (1);
}

static void	test_permutations(int maxn)
{
	int	p[8];
	int	n;
	int	i;
	int	f;

	for (n = 1; n <= maxn; n++)
	{
		for (i = 0; i < n; i++)
			p[i] = i - n / 2;
		do
		{
			for (f = 0; f < 5; f++)
			{
				if (f == 4)
					continue ;
				sort_case("permutacion", g_flags[f], p, n, 0, 0);
			}
		}
		while (next_perm(p, n));
		printf("   n=%d completado\n", n);
		fflush(stdout);
	}
}

static void	test_fuzz(void)
{
	static const int	sizes[] = {7, 8, 9, 10, 11, 12, 13, 15, 17, 20, 25, 33,
		50, 64, 100, 128, 200, 250, 500, 0};
	int					*v;
	int					s;
	int					d;
	int					f;
	int					n;

	v = malloc(6000 * sizeof(int));
	for (s = 0; sizes[s]; s++)
	{
		n = sizes[s];
		if (g_quick && n > 100)
			break ;
		for (d = 0; d < NDIST; d++)
		{
			gen(d, v, n);
			for (f = 0; f < 5; f++)
				sort_case(g_dist[d], g_flags[f], v, n, rand() % 4, d == 1);
		}
		printf("   n=%d completado\n", n);
		fflush(stdout);
	}
	free(v);
}

static void	test_big(void)
{
	static const int	sizes[] = {1000, 2000, 5000, 0};
	int					*v;
	int					s;
	int					n;
	int					f;

	v = malloc(6000 * sizeof(int));
	for (s = 0; sizes[s]; s++)
	{
		n = sizes[s];
		if (n == 5000 && !g_full)
			break ;
		for (f = 0; f < 5; f++)
		{
			if (f == 1)
				continue ;
			gen(0, v, n);
			sort_case("grande", g_flags[f], v, n, 0, 0);
			gen(2, v, n);
			sort_case("grande inversa", g_flags[f], v, n, 0, 0);
		}
		printf("   n=%d completado\n", n);
		fflush(stdout);
	}
	free(v);
}

/* ---------- --bench ---------- */

static long	inversions(const int *v, int n, long *pairs)
{
	long	m;
	int		i;
	int		j;

	m = 0;
	*pairs = 0;
	for (i = 0; i < n; i++)
		for (j = i + 1; j < n; j++)
		{
			(*pairs)++;
			if (v[i] > v[j])
				m++;
		}
	return (m);
}

static void	bench_case(const char *flag, const int *v, int n)
{
	char		*base[2];
	char		**args;
	char		**args2;
	int			na;
	t_res		r;
	t_res		r2;
	long		cnt[11];
	long		bc[11];
	long		pairs;
	long		mis;
	double		dis;
	char		name[64];
	char		cls[64];
	char		msg[256];
	const char	*p;
	int			ok;
	int			nl;

	(void)base;
	args = build_args(flag, v, n, 0, &na);
	args2 = malloc((na + 2) * sizeof(char *));
	args2[0] = strdup("--bench");
	memcpy(args2 + 1, args, na * sizeof(char *));
	r2 = run(args, na);
	r = run(args2, na + 1);
	snprintf(name, sizeof(name), "bench [%s] n=%d", *flag ? flag : "(def)", n);
	msg[0] = '\0';
	ok = 1;
	if (r.code >= 124)
		ok = (snprintf(msg, sizeof(msg), "CRASH/TIMEOUT"), 0);
	else if (strcmp(r.out, r2.out))
		ok = (snprintf(msg, sizeof(msg), "--bench cambia la salida stdout"), 0);
	else if (check_out(v, n, r.out, cnt, msg))
		ok = 0;
	if (ok)
	{
		nl = 0;
		for (p = r.err; *p; p++)
			nl += (*p == '\n');
		if (nl != 5 || strncmp(r.err, "[bench] disorder:", 17))
			ok = (snprintf(msg, sizeof(msg),
						"stderr deberia tener 5 lineas [bench] (hay %d)", nl), 0);
	}
	if (ok)
	{
		mis = inversions(v, n, &pairs);
		dis = pairs ? 100.0 * mis / pairs : 0.0;
		cls[0] = '\0';
		{
			double	shown;
			char	st[64];
			long	t2;

			shown = -1;
			sscanf(r.err, "[bench] disorder: %lf%%", &shown);
			if (shown < dis - 0.0101 || shown > dis + 0.0101)
				ok = (snprintf(msg, sizeof(msg),
							"desorden mostrado %.2f%% pero el real es %.2f%%",
							shown, dis), 0);
			p = strstr(r.err, "strategy: ");
			if (ok && p && sscanf(p, "strategy: %63s / %63[^\n]", st, cls) == 2)
			{
				const char	*want = !*flag || !strcmp(flag, "--adaptive")
					? "Adaptive" : !strcmp(flag, "--simple") ? "Simple"
					: !strcmp(flag, "--medium") ? "Medium" : "Complex";

				if (strcmp(st, want))
					ok = (snprintf(msg, sizeof(msg), "strategy \"%s\" != \"%s\"",
								st, want), 0);
			}
			else if (ok)
				ok = (snprintf(msg, sizeof(msg), "linea strategy ilegible"), 0);
			p = strstr(r.err, "total_ops: ");
			t2 = -1;
			if (ok && p)
				sscanf(p, "total_ops: %ld", &t2);
			if (ok && t2 != total(cnt))
				ok = (snprintf(msg, sizeof(msg),
							"total_ops=%ld pero se imprimieron %ld", t2,
							total(cnt)), 0);
		}
	}
	if (ok)
	{
		memset(bc, -1, sizeof(bc));
		p = strstr(r.err, "[bench] sa:");
		if (!p || sscanf(p, "[bench] sa: %ld sb: %ld ss: %ld pa: %ld pb: %ld",
				&bc[0], &bc[1], &bc[2], &bc[3], &bc[4]) != 5)
			ok = (snprintf(msg, sizeof(msg), "linea sa/sb/ss/pa/pb ilegible"), 0);
		p = strstr(r.err, "[bench] ra:");
		if (ok && (!p || sscanf(p,
					"[bench] ra: %ld rb: %ld rr: %ld rra: %ld rrb: %ld rrr: %ld",
					&bc[5], &bc[6], &bc[7], &bc[8], &bc[9], &bc[10]) != 6))
			ok = (snprintf(msg, sizeof(msg), "linea ra/rb/... ilegible"), 0);
		for (nl = 0; ok && nl < 11; nl++)
			if (bc[nl] != cnt[nl])
				ok = (snprintf(msg, sizeof(msg),
							"contador %s: bench=%ld real=%ld", g_ops[nl],
							bc[nl], cnt[nl]), 0);
	}
	report(ok, name, msg, args2, na + 1);
	if (ok && !strcmp(flag, "--simple") && strncmp(cls, "O(n^2)", 6))
		(g_warn++, printf(YEL "[WARN]" RST " %s: clase \"%s\" (se esperaba O(n^2))\n", name, cls));
	if (ok && !strcmp(flag, "--complex") && strncmp(cls, "O(n log n)", 10))
		(g_warn++, printf(YEL "[WARN]" RST " %s: clase \"%s\" (se esperaba O(n log n))\n", name, cls));
	free(args2[0]);
	free(args2);
	free_args(args, na);
	free_res(&r);
	free_res(&r2);
}

static void	test_bench(void)
{
	static const int	sizes[] = {1, 2, 5, 6, 37, 100, 500, 0};
	int					*v;
	int					s;
	int					f;
	int					d;

	v = malloc(600 * sizeof(int));
	for (s = 0; sizes[s]; s++)
	{
		if (g_quick && sizes[s] > 100)
			break ;
		for (d = 0; d < 3; d++)
		{
			gen(d == 2 ? 3 : d, v, sizes[s]);
			for (f = 0; f < 5; f++)
				bench_case(g_flags[f], v, sizes[s]);
		}
	}
	free(v);
}

static void	test_determinism(void)
{
	int		*v;
	char	**args;
	int		na;
	t_res	r1;
	t_res	r2;
	int		f;

	v = malloc(200 * sizeof(int));
	gen(0, v, 150);
	for (f = 0; f < 5; f++)
	{
		args = build_args(g_flags[f], v, 150, 0, &na);
		r1 = run(args, na);
		r2 = run(args, na);
		report(!strcmp(r1.out, r2.out), "determinismo (misma entrada, "
			"misma salida)", g_flags[f], args, na);
		free_res(&r1);
		free_res(&r2);
		free_args(args, na);
	}
	free(v);
}

static void	test_perf(int n, int reps, long great, long good, long min)
{
	int		*v;
	int		k;
	long	ops;
	long	lo;
	long	hi;
	long	sum;
	int		bad;
	char	name[80];

	v = malloc(n * sizeof(int));
	lo = LONG_MAX;
	hi = 0;
	sum = 0;
	bad = 0;
	for (k = 0; k < reps; k++)
	{
		gen(0, v, n);
		ops = sort_case("rendimiento", "", v, n, 0, 0);
		if (ops < 0)
			continue ;
		sum += ops;
		lo = ops < lo ? ops : lo;
		hi = ops > hi ? ops : hi;
		bad += ops >= min;
	}
	snprintf(name, sizeof(name), "rendimiento %d numeros x%d", n, reps);
	printf("   n=%d: min=%ld media=%ld max=%ld -> peor caso: %s\n", n, lo,
		sum / reps, hi,
		hi < great ? GRN "EXCELENTE" RST : hi < good ? YEL "BUENO" RST
		: hi < min ? YEL "justo (aprueba)" RST : RED "NO APRUEBA" RST);
	report(bad == 0, name, "alguna lista supera el limite de aprobado", NULL, 0);
	if (hi >= great && hi < min)
		g_warn++;
	free(v);
}

static void	vg_tests(void)
{
	int	*v;
	int	d;
	int	f;

	section("valgrind: errores");
	test_errors();
	section("valgrind: permutaciones n<=4");
	test_permutations(4);
	section("valgrind: tamanos medios");
	v = malloc(600 * sizeof(int));
	for (d = 0; d < 3; d++)
		for (f = 0; f < 5; f++)
		{
			gen(d == 2 ? 0 : d, v, 100);
			sort_case("vg", g_flags[f], v, 100, rand() % 4, d == 1);
		}
	gen(0, v, 500);
	sort_case("vg", "", v, 500, 0, 0);
	free(v);
}

int	main(int argc, char **argv)
{
	unsigned int	seed;
	int				i;

	seed = (unsigned int)time(NULL);
	for (i = 1; i < argc; i++)
	{
		if (!strcmp(argv[i], "--quick"))
			g_quick = 1;
		else if (!strcmp(argv[i], "--full"))
			g_full = 1;
		else if (!strcmp(argv[i], "--valgrind"))
			g_vg = 1;
		else if (!strcmp(argv[i], "--seed") && i + 1 < argc)
			seed = (unsigned int)strtoul(argv[++i], NULL, 10);
		else
			g_bin = argv[i];
	}
	snprintf(g_out, sizeof(g_out), "/tmp/stress_out_%d.txt", (int)getpid());
	snprintf(g_err, sizeof(g_err), "/tmp/stress_err_%d.txt", (int)getpid());
	srand(seed);
	printf("== STRESS de %s  (semilla %u) ==\n", g_bin, seed);
	if (g_vg && system("command -v valgrind >/dev/null 2>&1"))
		return (printf("valgrind no esta instalado\n"), 2);
	if (g_vg)
		vg_tests();
	else
	{
		section("sin argumentos / solo flags");
		test_no_args();
		section("errores (deben dar \"Error\\n\" en stderr y nada en stdout)");
		test_errors();
		section("formatos validos raros");
		test_formats();
		section("todas las permutaciones");
		test_permutations(g_quick ? 5 : (g_full ? 7 : 6));
		section("fuzz: tamanos x distribuciones x estrategias");
		test_fuzz();
		if (!g_quick)
		{
			section("tamanos grandes");
			test_big();
		}
		section("--bench coherente");
		test_bench();
		section("determinismo");
		test_determinism();
		section("rendimiento (modo por defecto)");
		test_perf(100, g_quick ? 20 : 80, 700, 1500, 2000);
		test_perf(500, g_quick ? 8 : 30, 5500, 8000, 12000);
	}
	unlink(g_out);
	unlink(g_err);
	printf("\n%sOK: %d%s   %sFAIL: %d%s   %sAVISOS: %d%s\n", GRN, g_pass, RST,
		g_fail ? RED : GRN, g_fail, RST, YEL, g_warn, RST);
	if (g_fail)
		printf("(repite con --seed %u para reproducir)\n", seed);
	return (g_fail != 0);
}
