#include "../../Header/Linkd_list.h"
#include <string.h>

/* ============================================================ */
/*                       ANSI color codes                       */
/* ============================================================ */
#define C_RESET   "\033[0m"
#define C_BOLD    "\033[1m"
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
static int g_pass  = 0;
static int g_total = 0;

static void section(const char *name)
{
    printf("\n" C_BOLD C_CYAN "\xE2\x94\x8C\xE2\x94\x80 %s "
           C_RESET "\n", name);
}

/* CHECK(cond, label): record one assertion, never abort the suite so that
 * every case is exercised and the full picture is reported at the end.    */
static int check(int cond, const char *label)
{
    g_total++;
    if (cond)
    {
        g_pass++;
        printf(OK C_DIM "%s" C_RESET "\n", label);
        return 1;
    }
    printf(KO C_RED "%s" C_RESET "\n", label);
    return 0;
}

/* count how many nodes are in the list */
static int list_len(t_data *h)
{
    int n = 0;

    while (h)
    {
        n++;
        h = h->next;
    }
    return n;
}

/* ============================================================ */
/*                          AddToList                           */
/* ============================================================ */
static void test_add_to_list(void)
{
    section("AddToList");

    /* --- add into an empty list --- */
    t_data *list = NULL;
    AddToList(&list, "KEY1", "VAL1");
    check(list != NULL, "add on empty list -> head is set");
    check(list && strcmp((char *)list->Key, "KEY1") == 0,
          "head->Key == \"KEY1\"");
    check(list && strcmp((char *)list->Value, "VAL1") == 0,
          "head->Value == \"VAL1\"");
    check(list && list->next == NULL, "single node -> next is NULL");
    check(list && list->prev == NULL, "single node -> prev is NULL");

    /* --- stored strings are independent copies (ft_strdup) --- */
    char k[] = "MUTKEY";
    char v[] = "MUTVAL";
    t_data *copyl = NULL;
    AddToList(&copyl, k, v);
    k[0] = 'X';
    v[0] = 'X';
    check(copyl && strcmp((char *)copyl->Key, "MUTKEY") == 0,
          "Key is a deep copy (source mutation does not leak)");
    check(copyl && strcmp((char *)copyl->Value, "MUTVAL") == 0,
          "Value is a deep copy (source mutation does not leak)");
    CleanList(&copyl);

    /* --- append several: order + doubly-linked wiring --- */
    AddToList(&list, "KEY2", "VAL2");
    AddToList(&list, "KEY3", "VAL3");
    check(list_len(list) == 3, "three appends -> length 3");

    t_data *n1 = list;
    t_data *n2 = n1 ? n1->next : NULL;
    t_data *n3 = n2 ? n2->next : NULL;
    check(n2 && strcmp((char *)n2->Key, "KEY2") == 0,
          "append preserves order (2nd node == KEY2)");
    check(n3 && strcmp((char *)n3->Key, "KEY3") == 0,
          "append preserves order (3rd node == KEY3)");
    check(n3 && n3->next == NULL, "tail->next is NULL");

    /* forward / backward links are consistent */
    check(n2 && n2->prev == n1, "node2->prev points back to head");
    check(n3 && n3->prev == n2, "node3->prev points back to node2");
    check(n1 && n1->next == n2, "head->next points to node2");

    CleanList(&list);
}

/* ============================================================ */
/*                          FindByKey                           */
/* ============================================================ */
static void test_find_by_key(void)
{
    section("FindByKey");

    /* empty list -> NULL */
    check(FindByKey(NULL, "ANY") == NULL, "find in empty list -> NULL");

    t_data *list = NULL;
    AddToList(&list, "HOST", "localhost");
    AddToList(&list, "PORT", "8080");
    AddToList(&list, "USER", "admin");

    char *r = FindByKey(list, "PORT");
    check(r != NULL && strcmp(r, "8080") == 0,
          "find existing key \"PORT\" -> \"8080\"");

    r = FindByKey(list, "HOST");
    check(r != NULL && strcmp(r, "localhost") == 0,
          "find first key \"HOST\" -> \"localhost\"");

    r = FindByKey(list, "USER");
    check(r != NULL && strcmp(r, "admin") == 0,
          "find last key \"USER\" -> \"admin\"");

    check(FindByKey(list, "MISSING") == NULL,
          "find absent key -> NULL");

    CleanList(&list);
}

/* ============================================================ */
/*                         IsDuplicated                         */
/* ============================================================ */
static void test_is_duplicated(void)
{
    section("IsDuplicated");

    check(IsDuplicated(NULL, "ANY") == false,
          "duplicate check on empty list -> false");

    t_data *list = NULL;
    AddToList(&list, "ALPHA", "1");
    AddToList(&list, "BETA", "2");

    check(IsDuplicated(list, "ALPHA") == true,
          "existing key \"ALPHA\" -> true");
    check(IsDuplicated(list, "BETA") == true,
          "existing key \"BETA\" -> true");
    check(IsDuplicated(list, "GAMMA") == false,
          "absent key \"GAMMA\" -> false");

    CleanList(&list);
}

/* ============================================================ */
/*                          CleanList                           */
/* ============================================================ */
static void test_clean_list(void)
{
    section("CleanList");

    /* clean a populated list resets the head to NULL */
    t_data *list = NULL;
    AddToList(&list, "A", "1");
    AddToList(&list, "B", "2");
    AddToList(&list, "C", "3");
    CleanList(&list);
    check(list == NULL, "clean populated list -> head set to NULL");

    /* clean an already-empty list must not crash */
    t_data *empty = NULL;
    CleanList(&empty);
    check(empty == NULL, "clean already-empty list -> no crash, stays NULL");

    /* clean a single-node list */
    t_data *one = NULL;
    AddToList(&one, "ONLY", "X");
    CleanList(&one);
    check(one == NULL, "clean single-node list -> head set to NULL");

    /* list is reusable after clean */
    t_data *reuse = NULL;
    AddToList(&reuse, "K", "V");
    CleanList(&reuse);
    AddToList(&reuse, "K2", "V2");
    check(reuse != NULL && strcmp((char *)reuse->Key, "K2") == 0,
          "list is reusable after clean");
    CleanList(&reuse);
}

/* ============================================================ */
/*                            main                              */
/* ============================================================ */
static int report(void)
{
    int ok = (g_pass == g_total);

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
    printf(C_BOLD C_MAGENTA "\n  \xF0\x9F\x94\x97  Linked list test suite"
           C_RESET "\n");
    test_add_to_list();
    test_find_by_key();
    test_is_duplicated();
    test_clean_list();
    return report();
}
