#include "../../Header/Helpers_FN.h"
#include <string.h>

/* ============================================================ */
/*                       ANSI color codes                       */
/* ============================================================ */
#define C_RESET   "\033[0m"
#define C_BOLD     "\033[1m"
#define C_DIM     "\033[2m"
#define C_RED     "\033[31m"
#define C_GREEN   "\033[32m"
#define C_YELLOW  "\033[33m"
#define C_BLUE    "\033[34m"
#define C_MAGENTA "\033[35m"
#define C_CYAN    "\033[36m"

#define OK   C_GREEN "  \xE2\x9C\x94 OK " C_RESET
#define KO   C_RED   "  \xE2\x9C\x98 KO " C_RESET

/* running tally of passed / total checks */
static int g_pass = 0;
static int g_total = 0;

static void section(const char *name)
{
    printf("\n" C_BOLD C_CYAN "\xE2\x94\x8C\xE2\x94\x80 %s "
           C_RESET "\n", name);
}

/* ============================================================ */
/*                          ft_strlen                           */
/* ============================================================ */
static int check_strlen(const char *input)
{
    size_t got;
    size_t expected;

    g_total++;
    got = ft_strlen(input);
    expected = strlen(input);
    if (got != expected)
    {
        printf(KO C_DIM "ft_strlen(\"%s\")" C_RESET
               " = " C_RED "%zu" C_RESET ", expected " C_YELLOW "%zu" C_RESET "\n",
               input, got, expected);
        return 0;
    }
    g_pass++;
    printf(OK C_DIM "ft_strlen(\"%s\")" C_RESET
           " = " C_GREEN "%zu" C_RESET "\n", input, got);
    return 1;
}

static int test_strlen(void)
{
    section("ft_strlen");
    if (!check_strlen(""))
        return 0;
    if (!check_strlen("a"))
        return 0;
    if (!check_strlen("hello"))
        return 0;
    if (!check_strlen("a longer string with spaces"))
        return 0;
    return 1;
}

/* ============================================================ */
/*                          ft_strdup                           */
/* ============================================================ */
static int check_strdup(const char *input)
{
    char *copy;

    g_total++;
    copy = ft_strdup(input);
    if (!copy)
    {
        printf(KO C_DIM "ft_strdup(\"%s\")" C_RESET
               " returned " C_RED "NULL" C_RESET "\n", input);
        return 0;
    }
    if (strcmp(copy, input) != 0)
    {
        printf(KO C_DIM "ft_strdup(\"%s\")" C_RESET
               " -> " C_RED "\"%s\"" C_RESET " (content mismatch)\n", input, copy);
        free(copy);
        return 0;
    }
    if (copy == input)
    {
        printf(KO C_DIM "ft_strdup(\"%s\")" C_RESET
               " returned the " C_RED "same pointer" C_RESET "\n", input);
        free(copy);
        return 0;
    }
    g_pass++;
    printf(OK C_DIM "ft_strdup(\"%s\")" C_RESET
           " -> " C_GREEN "\"%s\"" C_RESET "\n", input, copy);
    free(copy);
    return 1;
}

static int test_strdup(void)
{
    section("ft_strdup");
    if (!check_strdup("hello"))
        return 0;
    if (!check_strdup(""))
        return 0;
    if (!check_strdup("with spaces and 1234"))
        return 0;
    return 1;
}

/* ============================================================ */
/*                          ft_strjoin                          */
/* ============================================================ */
static int check_strjoin(char *a, char *b, const char *expected)
{
    char *res;

    g_total++;
    res = ft_strjoin(a, b);
    /* expected == NULL means we expect ft_strjoin to return NULL */
    if (!expected)
    {
        if (res)
        {
            printf(KO C_DIM "ft_strjoin(NULL, NULL)" C_RESET
                   " -> " C_RED "\"%s\"" C_RESET ", expected " C_YELLOW "NULL" C_RESET "\n", res);
            free(res);
            return 0;
        }
        g_pass++;
        printf(OK C_DIM "ft_strjoin(NULL, NULL)" C_RESET
               " -> " C_GREEN "NULL" C_RESET "\n");
        return 1;
    }
    if (!res)
    {
        printf(KO "ft_strjoin returned " C_RED "NULL" C_RESET
               ", expected " C_YELLOW "\"%s\"" C_RESET "\n", expected);
        return 0;
    }
    if (strcmp(res, expected) != 0)
    {
        printf(KO "ft_strjoin -> " C_RED "\"%s\"" C_RESET
               ", expected " C_YELLOW "\"%s\"" C_RESET "\n", res, expected);
        free(res);
        return 0;
    }
    g_pass++;
    printf(OK C_DIM "ft_strjoin(\"%s\", \"%s\")" C_RESET
           " -> " C_GREEN "\"%s\"" C_RESET "\n",
           a ? a : "NULL", b ? b : "NULL", res);
    free(res);
    return 1;
}

static int test_strjoin(void)
{
    section("ft_strjoin");
    if (!check_strjoin("foo", "bar", "foobar"))
        return 0;
    if (!check_strjoin("", "bar", "bar"))
        return 0;
    if (!check_strjoin("foo", "", "foo"))
        return 0;
    if (!check_strjoin(NULL, "bar", "bar"))
        return 0;
    if (!check_strjoin("foo", NULL, "foo"))
        return 0;
    if (!check_strjoin(NULL, NULL, NULL))
        return 0;
    return 1;
}

/* ============================================================ */
/*                            main                              */
/* ============================================================ */
static int report(int ok)
{
    printf("\n" C_BOLD);
    if (ok)
        printf(C_GREEN "\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90 ALL PASSED  "
               "%d/%d \xE2\x95\x90\xE2\x95\x90\xE2\x95\x90" C_RESET "\n",
               g_pass, g_total);
    else
        printf(C_RED "\xE2\x95\x90\xE2\x95\x90\xE2\x95\x90 FAILED  "
               "%d/%d passed \xE2\x95\x90\xE2\x95\x90\xE2\x95\x90" C_RESET "\n",
               g_pass, g_total);
    return ok ? 0 : 1;
}

int main(void)
{
    printf(C_BOLD C_MAGENTA "\n  \xF0\x9F\xA7\xAA  Helpers_FN test suite" C_RESET "\n");
    if (!test_strlen())
        return report(0);
    if (!test_strdup())
        return report(0);
    if (!test_strjoin())
        return report(0);
    return report(1);
}
