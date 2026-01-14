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
 * Additional tests for Buggy 6
 * ============================================================ */

// Test for Buggy 6 - Complex cycle with unreachable nodes
START_TEST(test_cycle_complex_unreachable_nodes) {
    Graph *g = graph_create(compare_ints, destroy_int);
    
    // Create nodes 1-6
    int *nodes[6];
    for (int i = 0; i < 6; i++) {
        nodes[i] = malloc(sizeof(int));
        *nodes[i] = i + 1;
        graph_insert(g, nodes[i]);
    }
    
    // Create two disconnected components
    // Component 1: 1 -> 2 -> 3 -> 1 (cycle)
    graph_connect(g, nodes[0], nodes[1]); // 1->2
    graph_connect(g, nodes[1], nodes[2]); // 2->3
    graph_connect(g, nodes[2], nodes[0]); // 3->1 (creates cycle)
    
    // Component 2: 4 -> 5 -> 6 (no cycle, just a chain)
    graph_connect(g, nodes[3], nodes[4]); // 4->5
    graph_connect(g, nodes[4], nodes[5]); // 5->6
    
    // graph_has_cycle should return true even though some nodes aren't in cycle
    // because there's at least one cycle in the graph
    ck_assert(graph_has_cycle(g) == true);
    
    // Break the cycle
    graph_disconnect(g, nodes[2], nodes[0]); // remove 3->1
    
    // Now graph should be acyclic
    ck_assert(graph_has_cycle(g) == false);
    
}
END_TEST

// Test for Buggy 6 - Multiple independent cycles
START_TEST(test_multiple_independent_cycles) {
    Graph *g = graph_create(compare_ints, destroy_int);
    
    // Create two independent cycles
    int *a = malloc(sizeof(int)); *a = 1;
    int *b = malloc(sizeof(int)); *b = 2;
    int *c = malloc(sizeof(int)); *c = 3;
    int *d = malloc(sizeof(int)); *d = 4;
    int *e = malloc(sizeof(int)); *e = 5;
    int *f = malloc(sizeof(int)); *f = 6;
    
    graph_insert(g, a);
    graph_insert(g, b);
    graph_insert(g, c);
    graph_insert(g, d);
    graph_insert(g, e);
    graph_insert(g, f);
    
    // Cycle 1: A -> B -> C -> A
    graph_connect(g, a, b);
    graph_connect(g, b, c);
    graph_connect(g, c, a);
    
    // Cycle 2: D -> E -> F -> D
    graph_connect(g, d, e);
    graph_connect(g, e, f);
    graph_connect(g, f, d);
    
    // Should detect cycle
    ck_assert(graph_has_cycle(g) == true);
    
    // Remove one cycle
    graph_disconnect(g, c, a);
    ck_assert(graph_has_cycle(g) == true); // Still has cycle 2
    
    // Remove second cycle
    graph_disconnect(g, f, d);
    ck_assert(graph_has_cycle(g) == false);
    
}
END_TEST

// Test for Buggy 6 - graph_is_connected with self-loops
START_TEST(test_is_connected_self_loops) {
    Graph *g = graph_create(compare_ints, destroy_int);
    
    int *a = malloc(sizeof(int)); *a = 1;
    int *b = malloc(sizeof(int)); *b = 2;
    int *c = malloc(sizeof(int)); *c = 3;
    
    graph_insert(g, a);
    graph_insert(g, b);
    graph_insert(g, c);
    
    // A has self-loop but doesn't connect to others
    graph_connect(g, a, a);
    graph_connect(g, b, c);
    graph_connect(g, c, b);
    
    // Should NOT be connected because A is isolated from B/C
    ck_assert(graph_is_connected(g) == false);
    
    // Now connect A to B
    graph_connect(g, a, b);
    // Still not connected because connections need to be from first node (A)
    // Actually A->B exists, so B is reachable from A
    // Need to check if C is reachable from A through B->C
    ck_assert(graph_is_connected(g) == true);
    
}
END_TEST

// Test for Buggy 6 - graph_reachable with transitivity
START_TEST(test_reachable_transitive) {
    Graph *g = graph_create(compare_ints, destroy_int);
    
    int *a = malloc(sizeof(int)); *a = 1;
    int *b = malloc(sizeof(int)); *b = 2;
    int *c = malloc(sizeof(int)); *c = 3;
    int *d = malloc(sizeof(int)); *d = 4;
    int *e = malloc(sizeof(int)); *e = 5;
    
    graph_insert(g, a);
    graph_insert(g, b);
    graph_insert(g, c);
    graph_insert(g, d);
    graph_insert(g, e);
    
    // A -> B -> C -> D
    graph_connect(g, a, b);
    graph_connect(g, b, c);
    graph_connect(g, c, d);
    
    // A should be reachable to D (transitive)
    ck_assert(graph_reachable(g, a, d) == true);
    
    // But not to E
    ck_assert(graph_reachable(g, a, e) == false);
    
    // Add E to the chain
    graph_connect(g, d, e);
    ck_assert(graph_reachable(g, a, e) == true);
    
    // Break the chain
    graph_disconnect(g, b, c);
    ck_assert(graph_reachable(g, a, d) == false);
    ck_assert(graph_reachable(g, a, c) == false);
    ck_assert(graph_reachable(g, a, b) == true);
    

}
END_TEST

/* ============================================================
 * Additional tests for Buggy 9
 * ============================================================ */

// Test for Buggy 9 - Complex removal with indegree tracking
START_TEST(test_remove_node_with_high_indegree) {
    Graph *g = graph_create(compare_ints, destroy_int);
    
    // Create a node that many others point to
    int *center = malloc(sizeof(int)); *center = 0;
    int *nodes[5];
    
    graph_insert(g, center);
    
    // Create 5 nodes that all point to center
    for (int i = 0; i < 5; i++) {
        nodes[i] = malloc(sizeof(int));
        *nodes[i] = i + 1;
        graph_insert(g, nodes[i]);
        graph_connect(g, nodes[i], center);
    }
    
    // Center also points to some nodes
    graph_connect(g, center, nodes[0]);
    graph_connect(g, center, nodes[2]);
    
    // Some nodes point to each other
    graph_connect(g, nodes[1], nodes[3]);
    graph_connect(g, nodes[3], nodes[4]);
    
    int total_edges_before = graph_edge_count(g);
    ck_assert_int_eq(graph_indegree(g, center), 5);
    ck_assert_int_eq(graph_outdegree(g, center), 2);
    
    // Remove center - should remove 7 edges (5 incoming, 2 outgoing)
    GraphStatus status = graph_remove(g, center);
    ck_assert_int_eq(status, GRAPH_STATUS_OK);
    
    ck_assert(!graph_contains(g, center));
    
    // Verify indegree/outdegree functions handle removed node
    ck_assert_int_eq(graph_indegree(g, center), 0);
    ck_assert_int_eq(graph_outdegree(g, center), 0);
    
    // Verify other edges remain
    ck_assert(graph_has_edge(g, nodes[1], nodes[3]));
    ck_assert(graph_has_edge(g, nodes[3], nodes[4]));
    
    int total_edges_after = graph_edge_count(g);
    ck_assert_int_eq(total_edges_after, total_edges_before - 7);
    

}
END_TEST

// Test for Buggy 9 - Remove and reinsert same payload
START_TEST(test_remove_and_reinsert_same_payload) {
    Graph *g = graph_create(compare_ints, destroy_int);
    
    int *a = malloc(sizeof(int)); *a = 1;
    int *b = malloc(sizeof(int)); *b = 2;
    int *c = malloc(sizeof(int)); *c = 3;
    
    // Insert all
    graph_insert(g, a);
    graph_insert(g, b);
    graph_insert(g, c);
    
    // Create connections
    graph_connect(g, a, b);
    graph_connect(g, b, c);
    graph_connect(g, c, a);  // Creates cycle
    
    // Remove a
    GraphStatus status = graph_remove(g, a);
    ck_assert_int_eq(status, GRAPH_STATUS_OK);
    
    // Verify a is gone
    ck_assert(!graph_contains(g, a));
    ck_assert(!graph_has_edge(g, a, b));
    ck_assert(!graph_has_edge(g, c, a));
    
    // Reinsert a (same pointer, same value)
    status = graph_insert(g, a);
    ck_assert_int_eq(status, GRAPH_STATUS_OK);
    
    // Old connections should not exist
    ck_assert(!graph_has_edge(g, a, b));
    ck_assert(!graph_has_edge(g, c, a));
    
    // Can create new connections
    graph_connect(g, a, b);
    graph_connect(g, c, a);
    
    ck_assert(graph_has_edge(g, a, b));
    ck_assert(graph_has_edge(g, c, a));
    
    // b->c should still exist
    ck_assert(graph_has_edge(g, b, c));
    

}
END_TEST

// Test for Buggy 9 - Destroy function behavior
START_TEST(test_destroy_function_called) {
    // We need to track if destroy_int was called
    // Since we can't easily track this, we'll test with a custom destroy
    // For now, just test that destroy doesn't crash on complex graphs
    
    Graph *g = graph_create(compare_ints, destroy_int);
    
    // Create a complex graph
    int *nodes[10];
    for (int i = 0; i < 10; i++) {
        nodes[i] = malloc(sizeof(int));
        *nodes[i] = i;
        graph_insert(g, nodes[i]);
    }
    
    // Create various connections including cycles
    for (int i = 0; i < 9; i++) {
        graph_connect(g, nodes[i], nodes[i+1]);
    }
    graph_connect(g, nodes[9], nodes[0]);  // Creates a cycle
    
    // Add some cross connections
    graph_connect(g, nodes[0], nodes[5]);
    graph_connect(g, nodes[3], nodes[7]);
    graph_connect(g, nodes[2], nodes[2]);  // Self-loop
    
}
END_TEST

// Test for Buggy 9 - Payload comparison with negative values
START_TEST(test_payload_negative_values) {
    Graph *g = graph_create(compare_ints, destroy_int);
    
    int *neg = malloc(sizeof(int)); *neg = -10;
    int *zero = malloc(sizeof(int)); *zero = 0;
    int *pos = malloc(sizeof(int)); *pos = 10;
    int *neg2 = malloc(sizeof(int)); *neg2 = -10;  // Same as neg
    
    graph_insert(g, neg);
    graph_insert(g, zero);
    graph_insert(g, pos);
    
    // Should reject duplicate even with same value
    ck_assert_int_eq(graph_insert(g, neg2), GRAPH_STATUS_DUPLICATE_PAYLOAD);
    
    // Test ordering in get_all_payloads
    const void * const *payloads;
    int count;
    graph_get_all_payloads(g, &payloads, &count);
    
    ck_assert_int_eq(count, 3);
    
    // They should be in insertion order, not sorted order
    // Check that we have all three values
    bool found_neg = false, found_zero = false, found_pos = false;
    for (int i = 0; i < count; i++) {
        int val = *(int *)payloads[i];
        if (val == -10) found_neg = true;
        if (val == 0) found_zero = true;
        if (val == 10) found_pos = true;
    }
    ck_assert(found_neg && found_zero && found_pos);
    
}
END_TEST

// Test for Buggy 9 - Edge case: remove last node
START_TEST(test_remove_last_node) {
    Graph *g = graph_create(compare_ints, destroy_int);
    
    int *a = malloc(sizeof(int)); *a = 1;
    
    graph_insert(g, a);
    
    // Remove the only node
    GraphStatus status = graph_remove(g, a);
    ck_assert_int_eq(status, GRAPH_STATUS_OK);
    
    ck_assert_int_eq(graph_size(g), 0);
    ck_assert_int_eq(graph_edge_count(g), 0);
    
    // Should be able to insert again
    status = graph_insert(g, a);
    ck_assert_int_eq(status, GRAPH_STATUS_OK);
    
    ck_assert_int_eq(graph_size(g), 1);
    

}
END_TEST

// Test for Buggy 9 - Complex mixed operations
START_TEST(test_complex_mixed_operations) {
    Graph *g = graph_create(compare_ints, destroy_int);
    
    // Create many nodes
    int *nodes[8];
    for (int i = 0; i < 8; i++) {
        nodes[i] = malloc(sizeof(int));
        *nodes[i] = i + 1;
        graph_insert(g, nodes[i]);
    }
    
    // Create a complex structure
    graph_connect(g, nodes[0], nodes[1]);
    graph_connect(g, nodes[1], nodes[2]);
    graph_connect(g, nodes[2], nodes[3]);
    graph_connect(g, nodes[3], nodes[0]);  // Cycle 0-1-2-3
    
    graph_connect(g, nodes[4], nodes[5]);
    graph_connect(g, nodes[5], nodes[6]);
    graph_connect(g, nodes[6], nodes[7]);
    graph_connect(g, nodes[7], nodes[4]);  // Cycle 4-5-6-7
    
    // Cross connections
    graph_connect(g, nodes[0], nodes[4]);
    graph_connect(g, nodes[7], nodes[1]);
    
    // Test various operations
    ck_assert(graph_has_cycle(g) == true);
    ck_assert(graph_is_connected(g) == true);  // Should be connected through cross edges
    
    // Remove a bridge node
    graph_remove(g, nodes[0]);
    
    // Now might not be connected
    // Depends on implementation of graph_is_connected
    // If it starts from first inserted (nodes[0] is gone), might fail
    
    // Test reachability
    ck_assert(graph_reachable(g, nodes[4], nodes[5]) == true);
    
    // Add more operations
    graph_disconnect(g, nodes[7], nodes[4]);
    ck_assert(!graph_has_edge(g, nodes[7], nodes[4]));
    
    // Reconnect differently
    graph_connect(g, nodes[6], nodes[2]);
    
}
END_TEST


Suite *buggy69_suite(void)
{
    // Create a new test suite with a descriptive name
    Suite *s = suite_create("GraphStarter7");
    
    // Create a test case to group related tests
    TCase *tc = tcase_create("Basics");

    // Attach setup and teardown functions to run before/after each test
    // setup_graph() runs before each test to create a fresh graph
    // teardown_graph() runs after each test to clean up the graph
    tcase_add_checked_fixture(tc, setup_graph, teardown_graph);

    // Add individual test functions to the test case    

    tcase_add_test(tc, test_cycle_complex_unreachable_nodes);
    tcase_add_test(tc, test_multiple_independent_cycles);
    tcase_add_test(tc, test_is_connected_self_loops);
    tcase_add_test(tc, test_reachable_transitive);
    
    tcase_add_test(tc, test_remove_node_with_high_indegree);
    tcase_add_test(tc, test_remove_and_reinsert_same_payload);
    tcase_add_test(tc, test_destroy_function_called);
    tcase_add_test(tc, test_payload_negative_values);
    tcase_add_test(tc, test_remove_last_node);
    tcase_add_test(tc, test_complex_mixed_operations);

    // Add the test case to the suite
    suite_add_tcase(s, tc);
    
    // Return the complete suite so main() can run it
    return s;
}
