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

START_TEST(test_get_neighbors_high_count){
    int n = 100;
    int count;
    const void * const *neighbors;
    int *a = malloc(sizeof(int));
    *a = -1;

    graph_insert(g, a);

    /* Insert N neighbor nodes and connect them to center */
    for (int i = 0; i < n; i++) {
        int *n = malloc(sizeof(int));
        *n = i;

        ck_assert_int_eq(graph_insert(g, n), GRAPH_STATUS_OK);
        ck_assert_int_eq(graph_connect(g, a, n), GRAPH_STATUS_OK);
    }

    ck_assert_int_eq(graph_get_neighbors(g, a, &neighbors, &count), GRAPH_STATUS_OK);
    ck_assert_int_eq(count,n);

}END_TEST


Suite *getNeighbors_suite(void)
{
    // Create a new test suite with a descriptive name
    Suite *s = suite_create("GraphStarter2");
    
    // Create a test case to group related tests
    TCase *tc = tcase_create("Basics");

    // Attach setup and teardown functions to run before/after each test
    // setup_graph() runs before each test to create a fresh graph
    // teardown_graph() runs after each test to clean up the graph
    tcase_add_checked_fixture(tc, setup_graph, teardown_graph);

    tcase_add_test(tc,test_get_neighbors);
    tcase_add_test(tc,test_get_neighbors_missing_vertices);
    tcase_add_test(tc,test_get_neighbors_missing_arg);
    tcase_add_test(tc,test_get_neighbors_0or1_edges);
    tcase_add_test(tc,test_get_neighbors_high_count);

    
    // Add the test case to the suite
    suite_add_tcase(s, tc);
    
    // Return the complete suite so main() can run it
    return s;
}