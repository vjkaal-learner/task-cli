#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#include "./../inc/task.h"  // your Task struct, tasks array, newTask(), initializeList(), taskId

static int id = 1;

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

static int fillList() {
    int res = newTask("Task 1");
    res = newTask("Task 2");
    return 0;
}


static void test_setTaskStatusDone_tasks_are_null(void **state) {
    (void)state;
    int res = setTaskStatusDone(id);

    assert_null(tasks);
    assert_int_equal(res, -1);
}

static void test_setTaskStatusDone_id_greaterthan_taskId(void **state) {
    (void)state;
    int id = 4;
    fillList();
    int res = setTaskStatusDone(id);

    assert_non_null(tasks);
    assert_true(id > taskId);
    assert_int_equal(res, -2);
}

static void test_setTaskStatusDone_desc_defined(void **state) {
    (void)state;
    fillList();
    int id = 1;
    int res = setTaskStatusDone(id);
    
    printList();

    assert_non_null(tasks);
    assert_true(id < taskId);
    assert_int_equal(res, 0);
    assert_int_equal(tasks[1].status, 3);
    // assert_string_equal(tasks[1].desc, description);
}



// main() to run all tests
int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test_setup_teardown(test_setTaskStatusDone_tasks_are_null, setup, teardown),
        cmocka_unit_test_setup_teardown(test_setTaskStatusDone_id_greaterthan_taskId, setup, teardown),
        cmocka_unit_test_setup_teardown(test_setTaskStatusDone_desc_defined, setup, teardown),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
