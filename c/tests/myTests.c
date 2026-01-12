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

/* ============================================================
 * Test 1: Inserting a single vertex
 * Tests that graph_insert successfully adds one vertex
 * ============================================================ */

START_TEST(test_insert_single_vertex)
{
    // Allocate and initialize a single integer
    int *value = malloc(sizeof(int));
    *value = 42;
 
    // Insert the vertex and verify success
    ck_assert_int_eq(graph_insert(g, value), GRAPH_STATUS_OK);
    
    // Verify the graph now has size 1
    ck_assert_int_eq(graph_size(g), 1);
}
END_TEST

/* ============================================================
 * Test 2: Connecting two vertices
 * Tests that graph_connect creates an edge between two vertices
 * ============================================================ */

START_TEST(test_connect_two_vertices)
{
    // Create two vertices
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    *a = 10;
    *b = 20;
    
    // Insert both vertices into the graph
    graph_insert(g, a);
    graph_insert(g, b);

    // Connect a → b and verify success
    ck_assert_int_eq(graph_connect(g, a, b), GRAPH_STATUS_OK);
    
    // Verify the edge exists
    ck_assert(graph_has_edge(g, a, b));
}
END_TEST

/* ============================================================
 * Test 3: Insert Duplicate vertices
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

    free(b);
}
END_TEST

/* ============================================================
 * Test 4: Insert Duplicate edges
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
    ck_assert_int_eq(graph_connect(g, a, b), GRAPH_STATUS_OK);;
    ck_assert_int_eq(graph_connect(g, a, b),GRAPH_STATUS_DUPLICATE_EDGE);
    
}
END_TEST
/* ============================================================
 * Test 5: g, from or to is empty 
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
    
}
END_TEST

//TEST 6
//testing if neighbors are correctly displayed 
START_TEST(test_get_neighbors){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    int *c = malloc(sizeof(int));
    *a = 20;
    *b = 30;
    *c = 10;

    //insert vertices in the graph g
    graph_insert(g, a);
    graph_insert(g, b);
    graph_insert(g, c);

    //connect a->b and b->c
    graph_connect(g, a, b);
    graph_connect(g, a, c);
    
    //now lets check neibours with the graph_get_neighbors func
    const void * const *neighbors;
    int count; 
    
    ck_assert_int_eq(graph_get_neighbors(g,a,&neighbors,&count), GRAPH_STATUS_OK);

    ck_assert_int_eq(count, 2);
    ck_assert_int_eq(*(int *)neighbors[0],30);
    ck_assert_int_eq(*(int *)neighbors[1],10);

}
END_TEST

//TEST 7
//check if graph_get_neighbors returns graph status not found if payload is missing
START_TEST(test_get_neighbors_missing_vertices){
    int *a = malloc(sizeof(int));
    *a = 20;
    //insert vertices in the graph g
    graph_insert(g, a);
    
    //now lets check neibours with the graph_get_neighbors func
    const void * const *neighbors;
    int count=0; 

    //never inserted 
    int dummy=42;


    ck_assert_int_eq(graph_get_neighbors(g,&dummy,&neighbors,&count), GRAPH_STATUS_NOT_FOUND);

    ck_assert_int_eq(count, 0);
    //ck_assert_int_eq(**(int *)neighbors[0],NULL);
    //ck_assert_int_eq(*(int *)neighbors[1],10);

}
END_TEST

//TEST 8
//check if graph_get_neighbors returns graph status not found if args are missing
START_TEST(test_get_neighbors_missing_arg){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    *a = 20;
    *b = 10;
    
    //insert vertices in the graph g
    graph_insert(g, a);
    graph_insert(g, b);

    graph_connect(g, a, b);
    
    //now lets check neibours with the graph_get_neighbors func
    const void * const *neighbors;
    int count=0; 

    ck_assert_int_eq(graph_get_neighbors(g,a,&neighbors,NULL), GRAPH_STATUS_NULL_ARGUMENT);
    ck_assert_int_eq(graph_get_neighbors(g,NULL,&neighbors,&count), GRAPH_STATUS_NULL_ARGUMENT);
    ck_assert_int_eq(graph_get_neighbors(NULL,a,&neighbors,&count), GRAPH_STATUS_NULL_ARGUMENT);


}
END_TEST

//TEST 9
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
    ck_assert_int_eq(graph_size(NULL), GRAPH_STATUS_OK );
   
}
END_TEST

//TEST 10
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

//TEST 11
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
    ck_assert_int_eq(graph_outdegree(g, b), GRAPH_STATUS_OK);
    ck_assert_int_eq(graph_outdegree(g, NULL), GRAPH_STATUS_OK);
    ck_assert_int_eq(graph_outdegree(NULL, c), GRAPH_STATUS_OK);
   
}
END_TEST

//TEST 12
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
    graph_connect(g, a, c);

    ck_assert(graph_has_edge(g, a, b));
    ck_assert(!graph_has_edge(g, c, b));
    ck_assert(!graph_has_edge(g, NULL, b));
    ck_assert(!graph_has_edge(g, c, NULL));
    ck_assert(!graph_has_edge(NULL, c, b));
   
}
END_TEST

//TEST 13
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
    ck_assert_int_eq(graph_indegree(g, b), GRAPH_STATUS_OK);
    ck_assert_int_eq(graph_indegree(g, NULL), GRAPH_STATUS_OK);
    ck_assert_int_eq(graph_indegree(NULL, c), GRAPH_STATUS_OK);
   
}
END_TEST

//TEST 14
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

    ck_assert_int_eq(graph_edge_count(g),  GRAPH_STATUS_OK);

    graph_connect(g, b, a);
    graph_connect(g, c, a);
    graph_connect(g, c, b);

    ck_assert_int_eq(graph_edge_count(g), 3);
    ck_assert_int_eq(graph_edge_count(NULL), GRAPH_STATUS_OK);
   
}
END_TEST

Suite *myTests_suite(void)
{
    // Create a new test suite with a descriptive name
    Suite *s = suite_create("GraphStarter");
    
    // Create a test case to group related tests
    TCase *tc = tcase_create("Basics");

    // Attach setup and teardown functions to run before/after each test
    // setup_graph() runs before each test to create a fresh graph
    // teardown_graph() runs after each test to clean up the graph
    tcase_add_checked_fixture(tc, setup_graph, teardown_graph);

    // Add individual test functions to the test case
    tcase_add_test(tc, test_insert_single_vertex);
    tcase_add_test(tc, test_connect_two_vertices);
    tcase_add_test(tc,test_insert_duplicate_vertices);
    tcase_add_test(tc,test_duplicate_edges);
    tcase_add_test(tc,test_Empty_edges);
    tcase_add_test(tc,test_get_neighbors);
    tcase_add_test(tc,test_get_neighbors_missing_vertices);
    tcase_add_test(tc,test_get_neighbors_missing_arg);
    tcase_add_test(tc,test_graph_size);
    tcase_add_test(tc,test_graph_contains);
    tcase_add_test(tc,test_graph_outdegree);
    tcase_add_test(tc,test_graph_has_edge);
    tcase_add_test(tc,test_graph_indegree);
    tcase_add_test(tc,test_graph_edge_count);

    // Add the test case to the suite
    suite_add_tcase(s, tc);
    
    // Return the complete suite so main() can run it
    return s;
}