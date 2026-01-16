#include <check.h>
#include <stdlib.h>
#include "graph.h"

/* ============================================================
 * Integer compare/destroy callbacks for initializing the graph
 * ============================================================ */

static int compare_ints(const void *a, const void *b) {
    const int *ia = a;
    const int *ib = b;
    if (*ia < *ib) return -1;
    if (*ia > *ib) return 1;
    return 0;
}

static void destroy_int(void *p) {
    free(p);
}

/* ============================================================
 * Setup and Teardown fixtures
 * ============================================================ */

static Graph *g = NULL;

static void setup_graph(void)
{
    g = graph_create(compare_ints, destroy_int);
    ck_assert_ptr_nonnull(g);
}

static void teardown_graph(void)
{
    /* graph_destroy must call destroy_int on all payloads */
    graph_destroy(g);
    g = NULL;
}

/* ============================================================== */
//Tests Start

// TEST 31: graph_has_cycle should detect simple cycles
START_TEST(test_graph_has_cycle_true){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    int *c = malloc(sizeof(int));
    *a = 20;
    *b = 10;
    *c = 5;
    
    graph_insert(g, a);
    graph_insert(g, b);
    graph_insert(g, c);

    graph_connect(g, a, b);
    graph_connect(g, b, c);
    graph_connect(g, c, a);

    ck_assert(graph_has_cycle(g));
    ck_assert(!graph_has_cycle(NULL));
}END_TEST

// TEST 32: graph_has_cycle should return false for acyclic graphs
START_TEST(test_graph_has_cycle_false){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    int *c = malloc(sizeof(int));
    *a = 20;
    *b = 10;
    *c = 5;
    
    graph_insert(g, a);
    graph_insert(g, b);
    graph_insert(g, c);

    graph_connect(g, a, b);
    graph_connect(g, c, a);

    ck_assert(!graph_has_cycle(g));
    ck_assert(!graph_has_cycle(NULL));
}END_TEST

// TEST 33: graph_has_cycle should detect self-loop cycles
START_TEST(test_graph_has_cycle_single){
    int *a = malloc(sizeof(int));
    *a = 20;
    
    graph_insert(g, a);
    graph_connect(g, a, a);

    ck_assert(graph_has_cycle(g));
    ck_assert(!graph_has_cycle(NULL));
}END_TEST

// TEST 34: graph_has_cycle should detect indirect cycles
START_TEST(test_graph_has_cycle_indirect) {
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    int *c = malloc(sizeof(int));
    *a = 1; *b = 2; *c = 3;

    graph_insert(g, a);
    graph_insert(g, b);
    graph_insert(g, c);

    graph_connect(g, a, b);
    graph_connect(g, b, c);
    graph_connect(g, c, b);

    ck_assert(graph_has_cycle(g));
}END_TEST

// TEST 35: graph_has_cycle should detect cycles in partial components
START_TEST(test_graph_has_cycle_partial){
    int *a=malloc(sizeof(int));
    int *b=malloc(sizeof(int));
    int *c=malloc(sizeof(int));
    int *d=malloc(sizeof(int));
    *a=1; *b=2; *c=3; *d=4;

    graph_insert(g,a);
    graph_insert(g,b);
    graph_insert(g,c);
    graph_insert(g,d);

    graph_connect(g,a,b);
    graph_connect(g,b,a);
    graph_connect(g,c,d);

    ck_assert(graph_has_cycle(g));
}END_TEST

// TEST 36: graph_remove should remove vertex and associated edges
START_TEST(test_graph_remove){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    int *c = malloc(sizeof(int));
    int *d = malloc(sizeof(int));
    *a = 20;
    *b = 10;
    *c = 5;
    *d = 7;
    
    graph_insert(g, a);
    graph_insert(g, b);
    graph_insert(g, c);

    graph_connect(g, a, b);
    graph_connect(g, b, c);

    ck_assert_int_eq(graph_remove(g, b), GRAPH_STATUS_OK);
    ck_assert_int_eq(graph_remove(g, d), GRAPH_STATUS_NOT_FOUND);
    ck_assert(!graph_has_edge(g, a, b));
    ck_assert(!graph_has_edge(g, b, c));
    ck_assert_int_eq(graph_remove(g, NULL), GRAPH_STATUS_NULL_ARGUMENT);
    ck_assert_int_eq(graph_remove(NULL, c), GRAPH_STATUS_NULL_ARGUMENT);
    ck_assert_int_eq(graph_edge_count(g), 0);

}END_TEST


Suite *cycleRemove_suite(void)
{
    // Create a new test suite with a descriptive name
    Suite *s = suite_create("cycleRemove");
    
    // Create a test case to group related tests
    TCase *tc = tcase_create("Basics");

    // Attach setup and teardown functions to run before/after each test
    // setup_graph() runs before each test to create a fresh graph
    // teardown_graph() runs after each test to clean up the graph
    tcase_add_checked_fixture(tc, setup_graph, teardown_graph);

    // Add individual test functions to the test case    

    tcase_add_test(tc,test_graph_has_cycle_true);
    tcase_add_test(tc,test_graph_has_cycle_false);
    tcase_add_test(tc,test_graph_has_cycle_single);
    tcase_add_test(tc,test_graph_has_cycle_indirect);
    tcase_add_test(tc,test_graph_has_cycle_partial);

    tcase_add_test(tc,test_graph_remove);

    // Add the test case to the suite
    suite_add_tcase(s, tc);
    
    // Return the complete suite so main() can run it
    return s;
}