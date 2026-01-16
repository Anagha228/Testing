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

// TEST 37: graph_is_connected should return true for connected graph
START_TEST(test_graph_is_connected_true){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    *a = 20;
    *b = 10;
    
    graph_insert(g, a);
    graph_insert(g, b);

    graph_connect(g, a, b);

    ck_assert(graph_is_connected(g));
    ck_assert(!graph_is_connected(NULL));
}END_TEST

// TEST 38: graph_is_connected should return false for disconnected graph
START_TEST(test_graph_is_connected_false){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    int *c = malloc(sizeof(int));
    *a = 20;
    *b = 10;
    *c = 5;
    
    graph_insert(g, a);
    graph_insert(g, b);
    graph_insert(g, c);

    ck_assert(!graph_is_connected(g));
    ck_assert(!graph_is_connected(NULL));
}END_TEST

// TEST 39: graph_is_connected should treat single vertex as connected
START_TEST(test_graph_is_connected_false_single){
    int *a = malloc(sizeof(int));
    *a = 20;
    
    graph_insert(g, a);

    ck_assert(graph_is_connected(g));
}END_TEST

// TEST 40: graph_is_connected should detect multiple disconnected components
START_TEST(test_graph_is_connected_multiple_components){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    int *c = malloc(sizeof(int));
    int *d = malloc(sizeof(int));
    *a=1; *b=2; *c=3; *d=4;

    graph_insert(g,a);
    graph_insert(g,b);
    graph_insert(g,c);
    graph_insert(g,d);

    graph_connect(g,a,b);
    graph_connect(g,c,d);

    ck_assert(!graph_is_connected(g));
}END_TEST

// TEST 41: graph_is_connected should respect first inserted vertex
START_TEST(test_graph_is_connected_respects_first_inserted){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    int *c = malloc(sizeof(int));
    *a = 1; *b = 2; *c = 3;

    graph_insert(g, a);
    graph_insert(g, b);
    graph_insert(g, c);

    graph_connect(g, b, a);
    graph_connect(g, b, c);

    ck_assert(!graph_is_connected(g));
}END_TEST

// TEST 42: graph_disconnect should remove existing edge
START_TEST(test_graph_disconnect){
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
    ck_assert_int_eq(graph_edge_count(g), 1);

    ck_assert_int_eq(graph_disconnect(g, a, b), GRAPH_STATUS_OK);

    ck_assert_int_eq(graph_edge_count(g), 0);
    ck_assert_int_eq(graph_disconnect(g, a, b), GRAPH_STATUS_NOT_FOUND);

    ck_assert_int_eq(graph_disconnect(g, c, b), GRAPH_STATUS_NOT_FOUND);
    ck_assert_int_eq(graph_disconnect(g, d, b), GRAPH_STATUS_NOT_FOUND);
    ck_assert_int_eq(graph_disconnect(g, NULL, b), GRAPH_STATUS_NULL_ARGUMENT);
    ck_assert_int_eq(graph_disconnect(g, c, NULL), GRAPH_STATUS_NULL_ARGUMENT);
    ck_assert_int_eq(graph_disconnect(NULL, c, b), GRAPH_STATUS_NULL_ARGUMENT);

}END_TEST

// TEST 43: graph_disconnect should only remove directed edge
START_TEST(test_graph_disconnect_directed_only){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    *a = 1;
    *b = 2;

    graph_insert(g, a);
    graph_insert(g, b);
    graph_connect(g, a, b);
    graph_connect(g, b, a);

    ck_assert_int_eq(graph_disconnect(g, a, b), GRAPH_STATUS_OK);
    ck_assert(!graph_has_edge(g, a, b));
    ck_assert(graph_has_edge(g, b, a));
}END_TEST

// TEST 44: graph_disconnect should fail when disconnecting twice
START_TEST(test_graph_disconnect_twice){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    *a = 1; *b = 2;

    graph_insert(g, a);
    graph_insert(g, b);
    graph_connect(g, a, b);

    ck_assert_int_eq(graph_disconnect(g, a, b), GRAPH_STATUS_OK);
    ck_assert_int_eq(graph_disconnect(g, a, b), GRAPH_STATUS_NOT_FOUND);
}END_TEST

// TEST 45: graph_disconnect should remove self-loop edges
START_TEST(test_graph_disconnect_self_loop){
    int *a = malloc(sizeof(int));
    *a = 1;

    graph_insert(g,a);
    graph_connect(g,a,a);

    ck_assert_int_eq(graph_disconnect(g,a,a), GRAPH_STATUS_OK);
    ck_assert(!graph_has_edge(g,a,a));
}END_TEST

// TEST 46: graph_disconnect should fail if vertex is missing
START_TEST(test_graph_disconnect_missing_vertex){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    *a=1; *b=2;

    graph_insert(g,a);

    ck_assert_int_eq(graph_disconnect(g, a, b), GRAPH_STATUS_NOT_FOUND);
}END_TEST

Suite *connectDisconnect_suite(void){

    // Create a new test suite with a descriptive name
    Suite *s = suite_create("connectDisconnect");
    
    // Create a test case to group related tests
    TCase *tc = tcase_create("Basics");

    // Attach setup and teardown functions to run before/after each test
    // setup_graph() runs before each test to create a fresh graph
    // teardown_graph() runs after each test to clean up the graph
    tcase_add_checked_fixture(tc, setup_graph, teardown_graph);

    // Add individual test functions to the test case    

    tcase_add_test(tc,test_graph_is_connected_true);
    tcase_add_test(tc,test_graph_is_connected_false);
    tcase_add_test(tc,test_graph_is_connected_false_single);
    tcase_add_test(tc,test_graph_is_connected_respects_first_inserted);
    tcase_add_test(tc,test_graph_is_connected_multiple_components);

    tcase_add_test(tc,test_graph_disconnect);
    tcase_add_test(tc,test_graph_disconnect_directed_only);
    tcase_add_test(tc,test_graph_disconnect_twice);
    tcase_add_test(tc,test_graph_disconnect_self_loop);
    tcase_add_test(tc,test_graph_disconnect_missing_vertex);

    // Add the test case to the suite
    suite_add_tcase(s, tc);
    
    // Return the complete suite so main() can run it
    return s;
}