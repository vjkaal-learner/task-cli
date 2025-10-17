#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>

#include "./../inc/task.h"  // your Task struct, tasks array, newTask(), initializeList(), taskId

// Reset global state before each test
static int setup(void **state) {
    (void)state;
    emptyList();
    return 0;
}

static int teardown(void **state) {
    (void)state;
    emptyList();
    return 0;
}


// Declare mock malloc
void *__wrap_malloc(size_t size) {
    check_expected(size);
    return mock_type(void *);
}

// Initialize Null List
static void test_initialize_null_list(void **state) {
    (void)state;
    int res = initializeList();

    // printList();

    assert_non_null(tasks);
    assert_int_equal(res, 1);
}

// Initialize non empty list
static void test_initialize_notNullList(void **state) {
    (void)state;
    int res1 = newTask("Hello Task");
    int res2 = initializeList();

    assert_non_null(tasks);
    assert_int_equal(res1, 1);
    assert_int_equal(res2, 0);
}

// main() to run all tests
int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test_setup_teardown(test_initialize_null_list, setup, teardown),
        cmocka_unit_test_setup_teardown(test_initialize_notNullList, setup, teardown),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
