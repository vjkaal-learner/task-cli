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

static void test_update_description_tasks_are_null(void **state) {
    (void)state;
    int res = updateTaskDescription(id, "Task 1 updated");

    assert_null(tasks);
    assert_int_equal(res, -1);
}

static void test_update_description_id_greaterthan_taskId(void **state) {
    (void)state;
    int id = 4;
    char* description = "task 4 updated";
    fillList();
    int res = updateTaskDescription(id, description);

    assert_non_null(tasks);
    assert_true(id > taskId);
    assert_int_equal(res, -2);
}

static void test_update_description_desc_defined(void **state) {
    (void)state;
    fillList();
    char* description = "Hello Task";
    int res = updateTaskDescription(1, description);
    
    //printList();

    assert_non_null(tasks);
    assert_true(id < taskId);
    assert_true(strlen(description) > 0);
    assert_int_equal(res, 0);
    assert_string_equal(tasks[1].desc, description);
}

static void test_update_description_set_null(void **state) {
    (void)state;
    fillList();
    char* description = "";
    int res = updateTaskDescription(1, description);


    assert_non_null(tasks);
    assert_true(id < taskId);
    assert_true(strlen(description) == 0);
    assert_string_equal(tasks[1].desc, description); 
    assert_int_equal(res, 0);
}

// main() to run all tests
int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test_setup_teardown(test_update_description_tasks_are_null, setup, teardown),
        cmocka_unit_test_setup_teardown(test_update_description_id_greaterthan_taskId, setup, teardown),
        cmocka_unit_test_setup_teardown(test_update_description_desc_defined, setup, teardown),
        cmocka_unit_test_setup_teardown(test_update_description_set_null, setup, teardown),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
