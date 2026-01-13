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

//TEST 7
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

    ck_assert_int_eq(*(int *)neighbors[0],30);
    ck_assert_int_eq(*(int *)neighbors[1],10);
    ck_assert_int_eq(count, 2);

}
END_TEST

//TEST 8
//check if graph_get_neighbors returns graph status not found if payload is missing
START_TEST(test_get_neighbors_missing_vertices){
    int *a = malloc(sizeof(int));
    *a = 20;
    //insert vertices in the graph g
    
    //now lets check neibours with the graph_get_neighbors func
    const void * const *neighbors;
    int count; 


    ck_assert_int_eq(graph_get_neighbors(g,a,&neighbors,&count), GRAPH_STATUS_NOT_FOUND);

}
END_TEST

//TEST 9
//check if graph_get_neighbors returns graph status not found if args are missing
START_TEST(test_get_neighbors_missing_arg){
    int *a = malloc(sizeof(int));
    *a = 20;

    //now lets check neibours with the graph_get_neighbors func
    const void * const *neighbors;
    int count=0; 

    ck_assert_int_eq(graph_get_neighbors(g,a,&neighbors,NULL), GRAPH_STATUS_NULL_ARGUMENT);
    ck_assert_int_eq(graph_get_neighbors(g,NULL,&neighbors,&count), GRAPH_STATUS_NULL_ARGUMENT);
    ck_assert_int_eq(graph_get_neighbors(NULL,a,&neighbors,&count), GRAPH_STATUS_NULL_ARGUMENT);
    ck_assert_int_eq(graph_get_neighbors(g, a, NULL, &count), GRAPH_STATUS_NULL_ARGUMENT);


}
END_TEST

//TEST 8
//check if graph_get_neighbors returns graph status not found if payload is missing
START_TEST(test_get_neighbors_0or1_edges){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    *a = 20;
    *b = 50;
    //insert vertices in the graph g
    graph_insert(g, a);
    graph_insert(g, b);

    graph_connect(g, a, b);

    //now lets check neibours with the graph_get_neighbors func
    const void * const *neighbors1;
    const void * const *neighbors2;
    int count; 
    int count1; 
    

    ck_assert_int_eq(graph_get_neighbors(g,a,&neighbors1,&count), GRAPH_STATUS_OK);
    ck_assert_int_eq(graph_get_neighbors(g,b,&neighbors2,&count1), GRAPH_STATUS_OK);
    ck_assert_int_eq(*(int *)neighbors1[0],50);
    ck_assert_int_eq(count, 1);
    ck_assert_int_eq(count1, 0);

}
END_TEST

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

//TEST 16
//testing if all payloads are correctly displayed  
START_TEST(test_graph_get_all_payloads){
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
    
    //now lets check neibours with the graph_get_neighbors func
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

}
END_TEST

//TEST 16
//testing if all payloads are correctly displayed  
START_TEST(test_graph_get_all_payloads_empty){
    
    const void * const *payloads;
    int count; 
   
    ck_assert_int_eq(graph_get_all_payloads(g,&payloads,&count), GRAPH_STATUS_OK);
    ck_assert_int_eq(count, 0);

}
END_TEST

//TEST 17
//check if graph_reachable returns correctly
START_TEST(test_graph_reachable){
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
    graph_connect(g, a, b);
    ck_assert(graph_reachable(g, b, a));
    ck_assert(graph_reachable(g, c, b));
    ck_assert(!graph_reachable(g, b, c));
    ck_assert(!graph_reachable(g, b, NULL));
    ck_assert(!graph_reachable(g, NULL, a));
    ck_assert(!graph_reachable(NULL, c, b));
   
}
END_TEST

//TEST 17
//check if graph_reachable returns correctly
START_TEST(test_graph_reachable_itself){
    int *a = malloc(sizeof(int));
    *a = 20;
    
    //insert vertices in the graph g
    graph_insert(g, a);

    graph_connect(g, a, a);
 
    ck_assert(graph_reachable(g, a, a));
   
}
END_TEST

START_TEST(test_graph_reachable_missing_vertex)
{
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    *a=1; *b=2;

    graph_insert(g,a);

    ck_assert(!graph_reachable(g, a, b));
}
END_TEST

START_TEST(test_graph_reachable_cycle_not_target)
{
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
}
END_TEST

//TEST 18
//check if graph_has_cycle returns correctly
START_TEST(test_graph_has_cycle_true){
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
    graph_connect(g, c, a);

    ck_assert(graph_has_cycle(g));
    ck_assert(!graph_has_cycle(NULL));
   
}
END_TEST

//TEST 19
//check if graph_has_cycle returns correctly
START_TEST(test_graph_has_cycle_false){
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
    graph_connect(g, c, a);

    ck_assert(!graph_has_cycle(g));
    ck_assert(!graph_has_cycle(NULL));
   
}
END_TEST

//TEST 18
//check if graph_has_cycle returns correctly
START_TEST(test_graph_has_cycle_single){
    int *a = malloc(sizeof(int));
    *a = 20;
    
    //insert vertices in the graph g
    graph_insert(g, a);

    graph_connect(g, a, a);

    ck_assert(graph_has_cycle(g));
    ck_assert(!graph_has_cycle(NULL));
   
}
END_TEST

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
}
END_TEST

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
}
END_TEST

//TEST 20
//check if graph_is_connected returns correctly
START_TEST(test_graph_is_connected_true){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    *a = 20;
    *b = 10;
    
    //insert vertices in the graph g
    graph_insert(g, a);
    graph_insert(g, b);

    graph_connect(g, a, b);

    ck_assert(graph_is_connected(g));
    ck_assert(!graph_is_connected(NULL));
   
}
END_TEST

//TEST 22
//check if graph_is_connected returns correctly
START_TEST(test_graph_is_connected_false){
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

    ck_assert(!graph_is_connected(g));
    ck_assert(!graph_is_connected(NULL));
   
}
END_TEST

//TEST 22
//check if graph_is_connected returns correctly
START_TEST(test_graph_is_connected_false_single){
    int *a = malloc(sizeof(int));
    *a = 20;
    
    //insert vertices in the graph g
    graph_insert(g, a);

    ck_assert(graph_is_connected(g));
   
}
END_TEST

START_TEST(test_graph_is_connected_multiple_components)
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
    graph_connect(g,c,d);

    ck_assert(!graph_is_connected(g));
}
END_TEST


START_TEST(test_graph_is_connected_respects_first_inserted)
{
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    int *c = malloc(sizeof(int));
    *a = 1; *b = 2; *c = 3;

    // a is root
    graph_insert(g, a);
    graph_insert(g, b);
    graph_insert(g, c);

    // b reaches everyone, a reaches no one
    graph_connect(g, b, a);
    graph_connect(g, b, c);

    ck_assert(!graph_is_connected(g));
}
END_TEST


//TEST 23
//check if graph_has_edge returns correctly
START_TEST(test_graph_disconnect){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    int *c = malloc(sizeof(int));
    int *d = malloc(sizeof(int));
    *a = 20;
    *b = 10;
    *c = 5;
    *d = 7;
    
    //insert vertices in the graph g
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
   
}
END_TEST

START_TEST(test_graph_disconnect_directed_only)
{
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
}
END_TEST

START_TEST(test_graph_disconnect_twice) {
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    *a = 1; *b = 2;

    graph_insert(g, a);
    graph_insert(g, b);
    graph_connect(g, a, b);

    ck_assert_int_eq(graph_disconnect(g, a, b), GRAPH_STATUS_OK);
    ck_assert_int_eq(graph_disconnect(g, a, b), GRAPH_STATUS_NOT_FOUND);
}
END_TEST

START_TEST(test_graph_disconnect_self_loop)
{
    int *a = malloc(sizeof(int));
    *a = 1;

    graph_insert(g,a);
    graph_connect(g,a,a);

    ck_assert_int_eq(graph_disconnect(g,a,a), GRAPH_STATUS_OK);
    ck_assert(!graph_has_edge(g,a,a));
}
END_TEST

START_TEST(test_graph_disconnect_missing_vertex)
{
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    *a=1; *b=2;

    graph_insert(g,a);

    ck_assert_int_eq(graph_disconnect(g, a, b), GRAPH_STATUS_NOT_FOUND);
}
END_TEST

//TEST 24
//check if graph_has_edge returns correctly
START_TEST(test_graph_remove){
    int *a = malloc(sizeof(int));
    int *b = malloc(sizeof(int));
    int *c = malloc(sizeof(int));
    int *d = malloc(sizeof(int));
    *a = 20;
    *b = 10;
    *c = 5;
    *d = 7;
    
    //insert vertices in the graph g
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
    tcase_add_test(tc,test_insert_null_vertices); 
    tcase_add_test(tc,test_insert_duplicate_vertices);

    tcase_add_test(tc,test_duplicate_edges);
    tcase_add_test(tc,test_connect_missing_argument);
    tcase_add_test(tc,test_Empty_edges);

    tcase_add_test(tc,test_get_neighbors);
    tcase_add_test(tc,test_get_neighbors_missing_vertices);
    tcase_add_test(tc,test_get_neighbors_missing_arg);
    tcase_add_test(tc,test_get_neighbors_0or1_edges);

    tcase_add_test(tc,test_graph_size);

    tcase_add_test(tc,test_graph_contains);

    tcase_add_test(tc,test_graph_outdegree);

    tcase_add_test(tc,test_graph_has_edge);
    tcase_add_test(tc,test_graph_has_edge_missing);

    tcase_add_test(tc,test_graph_indegree);

    tcase_add_test(tc,test_graph_edge_count);

    tcase_add_test(tc,test_graph_get_all_payloads);
    tcase_add_test(tc,test_graph_get_all_payloads_empty);

    tcase_add_test(tc,test_graph_reachable);
    tcase_add_test(tc,test_graph_reachable_itself);
    tcase_add_test(tc,test_graph_reachable_missing_vertex);
    tcase_add_test(tc,test_graph_reachable_cycle_not_target);

    tcase_add_test(tc,test_graph_has_cycle_true);
    tcase_add_test(tc,test_graph_has_cycle_false);
    tcase_add_test(tc,test_graph_has_cycle_single);
    tcase_add_test(tc,test_graph_has_cycle_indirect);
    tcase_add_test(tc,test_graph_has_cycle_partial);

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

    tcase_add_test(tc,test_graph_remove);

    // Add the test case to the suite
    suite_add_tcase(s, tc);
    
    // Return the complete suite so main() can run it
    return s;
}