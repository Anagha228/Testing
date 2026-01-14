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


//TEST 10
//check if graph size returns right things
START_TEST(test_graph_size){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    *a = 20;
    *b = 10;
    
    //insert vertices in the graph g
    graph_insert(g, a);
    graph_insert(g, b);

    ck_assert_int_eq(graph_size(g), 2);
    ck_assert_int_eq(graph_size(NULL), 0);
   
}
END_TEST

//TEST 11
//check if graph contains returns correctly
START_TEST(test_graph_contains){
   int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    *a = 20;
    *b = 10;
    
    //insert vertices in the graph g
    graph_insert(g, a);

    ck_assert(graph_contains(g,a));
    ck_assert(!graph_contains(g,b));
    ck_assert(!graph_contains(g,NULL));
   
}
END_TEST

//TEST 12
//check if graph outdegree returns correctly
START_TEST(test_graph_outdegree){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    int *c = malloc(sizeof(int));
    *a = 20;
    *b = 10;
    *c = 5;
    
    //insert vertices in the graph g
    graph_insert(g, a);
    graph_insert(g, b);
    graph_insert(g, c);

    graph_connect(g, a, b);
    graph_connect(g, a, c);

    ck_assert_int_eq(graph_outdegree(g, a), 2);
    ck_assert_int_eq(graph_outdegree(g, b), 0);
    ck_assert_int_eq(graph_outdegree(g, NULL), 0);
    ck_assert_int_eq(graph_outdegree(NULL, c), 0);

    const void * const *neighbors1;
    int count;

    ck_assert_int_eq(graph_get_neighbors(g,a,&neighbors1,&count), GRAPH_STATUS_OK);
    ck_assert_int_eq(*(int *)neighbors1[0],10);
    ck_assert_int_eq(*(int *)neighbors1[1],5);
    ck_assert_int_eq(count, 2);
   
}
END_TEST

//TEST 13
//check if graph_has_edge returns correctly
START_TEST(test_graph_has_edge){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    int *c = malloc(sizeof(int));
    *a = 20;
    *b = 10;
    *c = 5;
    
    //insert vertices in the graph g
    graph_insert(g, a);
    graph_insert(g, b);
    graph_insert(g, c);

    graph_connect(g, a, b);
    graph_connect(g, b, c);

    ck_assert(graph_has_edge(g, a, b));
    ck_assert(!graph_has_edge(g, a, c));
    ck_assert(!graph_has_edge(g, NULL, b));
    ck_assert(!graph_has_edge(g, c, NULL));
    ck_assert(!graph_has_edge(NULL, c, b));
   
}
END_TEST

//TEST 13
//check if graph_has_edge returns correctly
START_TEST(test_graph_has_edge_missing){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    *a = 20;
    *b = 10;
    //insert vertices in the graph g
    graph_insert(g, a);

    ck_assert(!graph_has_edge(g, a, b));

   
}
END_TEST

//TEST 14
//check if graph_indegree returns correctly
START_TEST(test_graph_indegree){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    int *c = malloc(sizeof(int));
    *a = 20;
    *b = 10;
    *c = 5;
    
    //insert vertices in the graph g
    graph_insert(g, a);
    graph_insert(g, b);
    graph_insert(g, c);

    graph_connect(g, b, a);
    graph_connect(g, c, a);

    ck_assert_int_eq(graph_indegree(g, a), 2);
    ck_assert_int_eq(graph_indegree(g, b), 0);
    ck_assert_int_eq(graph_indegree(g, NULL), 0);
    ck_assert_int_eq(graph_indegree(NULL, c), 0);

    const void * const *neighbors1;
    int count;

    ck_assert_int_eq(graph_get_neighbors(g,a,&neighbors1,&count), GRAPH_STATUS_OK);
    ck_assert_int_eq(count, 0);
   
}
END_TEST

//TEST 15
//check if graph_edge_count returns correctly
START_TEST(test_graph_edge_count){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    int *c = malloc(sizeof(int));
    *a = 20;
    *b = 10;
    *c = 5;
    
    //insert vertices in the graph g
    graph_insert(g, a);
    graph_insert(g, b);
    graph_insert(g, c);

    ck_assert_int_eq(graph_edge_count(g),  0);

    graph_connect(g, b, a);
    graph_connect(g, c, a);
    graph_connect(g, c, b);

    ck_assert_int_eq(graph_edge_count(g), 3);
    ck_assert_int_eq(graph_edge_count(NULL), 0);
   
}
END_TEST


Suite *smallMiscellaneous_suite(void)
{
    // Create a new test suite with a descriptive name
    Suite *s = suite_create("GraphStarter3");
    
    // Create a test case to group related tests
    TCase *tc = tcase_create("Basics");

    // Attach setup and teardown functions to run before/after each test
    // setup_graph() runs before each test to create a fresh graph
    // teardown_graph() runs after each test to clean up the graph
    tcase_add_checked_fixture(tc, setup_graph, teardown_graph);

    // Add individual test functions to the test case    

    tcase_add_test(tc,test_graph_size);

    tcase_add_test(tc,test_graph_contains);

    tcase_add_test(tc,test_graph_outdegree);

    tcase_add_test(tc,test_graph_has_edge);
    tcase_add_test(tc,test_graph_has_edge_missing);

    tcase_add_test(tc,test_graph_indegree);

    tcase_add_test(tc,test_graph_edge_count);

    // Add the test case to the suite
    suite_add_tcase(s, tc);
    
    // Return the complete suite so main() can run it
    return s;
}