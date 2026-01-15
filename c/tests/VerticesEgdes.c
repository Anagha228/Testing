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

START_TEST(test_create_null)
{
    ck_assert_ptr_null(graph_create(NULL,NULL));
}
END_TEST

START_TEST(test_insert_negative)
{
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));

    *a = -10;
    *b = -5;

    ck_assert_int_eq(graph_insert(g, a), GRAPH_STATUS_OK);
    ck_assert_int_eq(graph_insert(g, b), GRAPH_STATUS_OK);
}
END_TEST

START_TEST(test_insert_char_vertex)
{
    // Allocate and initialize a single integer
    char *letter = malloc(sizeof(char));
    *letter = 42;
 
    // Insert the vertex and verify success
    ck_assert_int_eq(graph_insert(g, letter), GRAPH_STATUS_OK);
    
    // Verify the graph now has size 1
    ck_assert_int_eq(graph_size(g), 1);
}
END_TEST

/* ============================================================
 * Test 3: Inserting a null stuff
 * Tests that graph_insert successfully gives null status 
 * ============================================================ */

START_TEST(test_insert_null_vertices)
{
    // Allocate and initialize a single integer
    int *value = malloc(sizeof(int));
    *value = 42;
 
    // Insert the vertex and verify null
    ck_assert_int_eq(graph_insert(NULL, value), GRAPH_STATUS_NULL_ARGUMENT);
    ck_assert_int_eq(graph_insert(g, NULL), GRAPH_STATUS_NULL_ARGUMENT);
    ck_assert_int_eq(graph_insert(NULL, NULL), GRAPH_STATUS_NULL_ARGUMENT);
    ck_assert_int_eq(graph_size(g), 0);


}
END_TEST

/* ============================================================
 * Test 4: Insert Duplicate vertices
 * Tests that graph insert doesnt create duplicate vertices
 * ============================================================ */

START_TEST(test_insert_duplicate_vertices){
    // Create two vertices
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    *a = 20;
    *b = 20;
    
    // Insert both vertices into the graph
    ck_assert_int_eq(graph_insert(g, a),GRAPH_STATUS_OK);
    ck_assert_int_eq(graph_insert(g, b),GRAPH_STATUS_DUPLICATE_PAYLOAD);
    ck_assert_int_eq(graph_size(g),1);
    ck_assert(graph_contains(g,a));
}
END_TEST

/* ============================================================
 * Test 5: Insert Duplicate edges
 * Tests that graph_connect doesnt create duplicate edges
 * ============================================================ */

START_TEST(test_duplicate_edges){
    // Create two vertices
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    *a = 20;
    *b = 30;
    
    graph_insert(g, a);
    graph_insert(g, b);

    // Insert both vertices into the graph
    ck_assert_int_eq(graph_connect(g, a, b), GRAPH_STATUS_OK);
    ck_assert_int_eq(graph_connect(g, a, b),GRAPH_STATUS_DUPLICATE_EDGE);
    ck_assert_int_eq(graph_edge_count(g),1);   
    
}
END_TEST
/* ============================================================
 * Test 6: g, from or to is empty 
 * Tests that graph_connect doesnt create empty
 * ============================================================ */

START_TEST(test_Empty_edges){
    // Create two vertices
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    *a = 20;
    *b = 30;
    
    graph_insert(g, a);
    graph_insert(g, b);

    // Insert both vertices into the graph
    ck_assert_int_eq(graph_connect(g, NULL, b), GRAPH_STATUS_NULL_ARGUMENT);
    ck_assert_int_eq(graph_connect(NULL, a, b), GRAPH_STATUS_NULL_ARGUMENT);
    ck_assert_int_eq(graph_connect(g, a, NULL), GRAPH_STATUS_NULL_ARGUMENT);
    ck_assert_int_eq(graph_connect(NULL, NULL, NULL), GRAPH_STATUS_NULL_ARGUMENT);
}
END_TEST

START_TEST(test_connect_missing_argument){
    // Create two vertices
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    int *c = malloc(sizeof(int));
    *a = 20;
    *b = 30;
    *c = 10;
    
    graph_insert(g, b);

    ck_assert_int_eq(graph_connect(g, a, b), GRAPH_STATUS_NOT_FOUND);
    ck_assert_int_eq(graph_connect(g, b, a), GRAPH_STATUS_NOT_FOUND);
    ck_assert_int_eq(graph_connect(g, c, a), GRAPH_STATUS_NOT_FOUND);
    ck_assert_int_eq(graph_connect(g, b, b), GRAPH_STATUS_OK);
}
END_TEST

START_TEST(test_reverse_edge_not_duplicate)
{
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    *a = 1; *b = 2;

    graph_insert(g, a);
    graph_insert(g, b);

    ck_assert_int_eq(graph_connect(g, a, b), GRAPH_STATUS_OK);
    ck_assert_int_eq(graph_connect(g, b, a), GRAPH_STATUS_OK);

    ck_assert_int_eq(graph_edge_count(g), 2);
}

START_TEST(test_self_loop_edge_count)
{
    int *a = malloc(sizeof(int));
    *a = 10;

    graph_insert(g, a);

    ck_assert_int_eq(graph_connect(g, a, a), GRAPH_STATUS_OK);
    ck_assert_int_eq(graph_edge_count(g), 1);
}
END_TEST

START_TEST(test_insert_same_pointer_twice)
{
    int *a = malloc(sizeof(int));
    *a = 99;

    ck_assert_int_eq(graph_insert(g, a), GRAPH_STATUS_OK);
    ck_assert_int_eq(graph_insert(g, a), GRAPH_STATUS_DUPLICATE_PAYLOAD);

    ck_assert_int_eq(graph_size(g), 1);
}
END_TEST

START_TEST(test_get_all_payloads_is_safe)
{
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    *a = 1; *b = 2;

    graph_insert(g, a);
    graph_insert(g, b);

    const void * const *payloads;
    int count;

    graph_get_all_payloads(g, &payloads, &count);

    // Mutate returned data (should NOT affect graph)
    *(int *)payloads[0] = 999;

    ck_assert(graph_contains(g, a));   // should still exist
    ck_assert_int_eq(graph_size(g), 2);
}
END_TEST

START_TEST(test_reachable_multi_hop)
{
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
    graph_connect(g,b,c);
    graph_connect(g,c,d);

    ck_assert(graph_reachable(g, a, d));
}
END_TEST

START_TEST(test_reachable_cycle_with_exit)
{
    int *a=malloc(sizeof(int));
    int *b=malloc(sizeof(int));
    int *c=malloc(sizeof(int));
    *a=1; *b=2; *c=3;

    graph_insert(g,a);
    graph_insert(g,b);
    graph_insert(g,c);

    graph_connect(g,a,b);
    graph_connect(g,b,a); // cycle
    graph_connect(g,b,c); // exit from cycle

    ck_assert(graph_reachable(g, a, c));
}
END_TEST


Suite *VerticesEdges_suite(void)
{
    // Create a new test suite with a descriptive name
    Suite *s = suite_create("GraphStarter1");
    
    // Create a test case to group related tests
    TCase *tc = tcase_create("Basics");

    // Attach setup and teardown functions to run before/after each test
    // setup_graph() runs before each test to create a fresh graph
    // teardown_graph() runs after each test to clean up the graph
    tcase_add_checked_fixture(tc, setup_graph, teardown_graph);

    // Add individual test functions to the test case 
    tcase_add_test(tc,test_create_null);
    tcase_add_test(tc,test_insert_negative);
    tcase_add_test(tc,test_reverse_edge_not_duplicate); 
    tcase_add_test(tc,test_self_loop_edge_count); 
    tcase_add_test(tc,test_insert_same_pointer_twice); 
    tcase_add_test(tc,test_get_all_payloads_is_safe); 
    tcase_add_test(tc,test_reachable_multi_hop); 
    tcase_add_test(tc,test_reachable_cycle_with_exit); 

    tcase_add_test(tc,test_insert_char_vertex); 
    tcase_add_test(tc,test_insert_null_vertices); 
    tcase_add_test(tc,test_insert_duplicate_vertices);

    tcase_add_test(tc,test_duplicate_edges);
    tcase_add_test(tc,test_connect_missing_argument);
    tcase_add_test(tc,test_Empty_edges);



    // Add the test case to the suite
    suite_add_tcase(s, tc);
    
    // Return the complete suite so main() can run it
    return s;
}