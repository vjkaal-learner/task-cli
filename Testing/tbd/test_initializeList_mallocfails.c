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


// Initialize null list malloc fails
static void test_initialize_null_list_malloc_fails(void **state) {
    (void)state;
    list_size = INT_MAX;

    // Expect malloc called with correct size
    expect_value(__wrap_malloc, size, list_size * sizeof(task));
    
    // Force malloc to return NULL
    will_return(__wrap_malloc, NULL);
    
    // Call the function and check return value
    int result = initializeList();
    assert_int_equal(result, -1);
}


// main() to run all tests
int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test_setup_teardown(test_initialize_null_list_malloc_fails, setup, teardown),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
