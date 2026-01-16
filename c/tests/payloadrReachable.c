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

// TEST 25: graph_get_all_payloads should return all vertex payloads
START_TEST(test_graph_get_all_payloads){ 
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    int *c = malloc(sizeof(int));
    *a = 20;
    *b = 30;
    *c = 10;

    graph_insert(g, a);
    graph_insert(g, b);
    graph_insert(g, c);
    
    const void * const *payloads;
    int count; 
    
    ck_assert_int_eq(graph_get_all_payloads(g,&payloads,&count), GRAPH_STATUS_OK);
    ck_assert_int_eq(count, 3);

    ck_assert_int_eq(*(int *)payloads[0],20);
    ck_assert_int_eq(*(int *)payloads[1],30);
    ck_assert_int_eq(*(int *)payloads[2],10);

    ck_assert_int_eq(graph_get_all_payloads(NULL,&payloads,&count), GRAPH_STATUS_NULL_ARGUMENT);
    ck_assert_int_eq(graph_get_all_payloads(g,NULL,&count), GRAPH_STATUS_NULL_ARGUMENT);
    ck_assert_int_eq(graph_get_all_payloads(g,&payloads,NULL), GRAPH_STATUS_NULL_ARGUMENT);

}END_TEST

// TEST 26: graph_get_all_payloads should handle empty graph
START_TEST(test_graph_get_all_payloads_empty){
    const void * const *payloads;
    int count; 
   
    ck_assert_int_eq(graph_get_all_payloads(g,&payloads,&count), GRAPH_STATUS_OK);
    ck_assert_int_eq(count, 0);
}END_TEST

// TEST 27: graph_reachable should detect reachable paths
START_TEST(test_graph_reachable){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    int *c = malloc(sizeof(int));
    *a = 20;
    *b = 10;
    *c = 5;
    
    graph_insert(g, a);
    graph_insert(g, b);
    graph_insert(g, c);

    graph_connect(g, b, a);
    graph_connect(g, c, a);
    graph_connect(g, a, b);

    ck_assert(graph_reachable(g, b, a));
    ck_assert(graph_reachable(g, c, b));
    ck_assert(!graph_reachable(g, b, c));
    ck_assert(!graph_reachable(g, b, NULL));
    ck_assert(!graph_reachable(g, NULL, a));
    ck_assert(!graph_reachable(NULL, c, b));

}END_TEST

// TEST 28: graph_reachable should return true for self-reachability
START_TEST(test_graph_reachable_itself){
    int *a = malloc(sizeof(int));
    *a = 20;
    
    graph_insert(g, a);
    graph_connect(g, a, a);
 
    ck_assert(graph_reachable(g, a, a));
}END_TEST

// TEST 29: graph_reachable should fail if target vertex is missing
START_TEST(test_graph_reachable_missing_vertex){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    *a=1; *b=2;

    graph_insert(g,a);
    ck_assert(!graph_reachable(g, a, b));
}END_TEST

// TEST 30: graph_reachable should not falsely succeed through cycles
START_TEST(test_graph_reachable_cycle_not_target){
    int *a=malloc(sizeof(int));
    int *b=malloc(sizeof(int));
    int *c=malloc(sizeof(int));
    *a=1; *b=2; *c=3;

    graph_insert(g,a);
    graph_insert(g,b);
    graph_insert(g,c);

    graph_connect(g,a,b);
    graph_connect(g,b,a);

    ck_assert(!graph_reachable(g,a,c));
}END_TEST


Suite *payloadReachable_suite(void){

    // Create a new test suite with a descriptive name
    Suite *s = suite_create("payloadReachable");
    
    // Create a test case to group related tests
    TCase *tc = tcase_create("Basics");

    // Attach setup and teardown functions to run before/after each test
    // setup_graph() runs before each test to create a fresh graph
    // teardown_graph() runs after each test to clean up the graph
    tcase_add_checked_fixture(tc, setup_graph, teardown_graph);

    // Add individual test functions to the test case    
    tcase_add_test(tc,test_graph_get_all_payloads);
    tcase_add_test(tc,test_graph_get_all_payloads_empty);

    tcase_add_test(tc,test_graph_reachable);
    tcase_add_test(tc,test_graph_reachable_itself);
    tcase_add_test(tc,test_graph_reachable_missing_vertex);
    tcase_add_test(tc,test_graph_reachable_cycle_not_target);

    // Add the test case to the suite
    suite_add_tcase(s, tc);
    
    // Return the complete suite so main() can run it
    return s;
}


