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


static void test_printList_tasks_are_null(void **state) {
    (void)state;
    int res = printList(id);

    assert_null(tasks);
    assert_int_equal(res, -1);
}

static void test_printList_noTasks(void **state) {
    (void)state;
    fillList();
    deleteTask(1);
    deleteTask(2);
    taskId = 1;
    int res = printList();

    assert_non_null(tasks);
    assert_int_equal(res, -2);
}

static void test_printList_tasks_defined(void **state) {
    (void)state;
    fillList();
    int res = printList();

    assert_non_null(tasks);
    assert_int_equal(res, 0);
}



// main() to run all tests
int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test_setup_teardown(test_printList_tasks_are_null, setup, teardown),
        cmocka_unit_test_setup_teardown(test_printList_noTasks, setup, teardown),
        cmocka_unit_test_setup_teardown(test_printList_tasks_defined, setup, teardown),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}

