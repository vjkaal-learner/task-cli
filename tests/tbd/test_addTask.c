#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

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

// 1️⃣ Add task with a normal description
static void test_newTask_with_description(void **state) {
    (void)state;
    int res = newTask("Hello Task");

    // printList();

    assert_non_null(tasks);
    assert_int_equal(tasks[1].id, 1);
    assert_string_equal(tasks[1].desc, "Hello Task");
    assert_int_equal(tasks[1].status, pending);
    assert_int_equal(tasks[1].isActive, 1);
}

// 2️⃣ Add task with empty description
static void test_newTask_empty_description(void **state) {
    (void)state;
    int res = newTask("");

    // printList();
    assert_non_null(tasks);
    assert_int_equal(tasks[1].id, 1);
    assert_string_equal(tasks[1].desc, "");  // should be empty string
    assert_int_equal(tasks[1].status, pending);
    assert_int_equal(tasks[1].isActive, 1);
}

// 3️⃣ Task IDs increment correctly
static void test_newTask_increments_taskId(void **state) {
    (void)state;

    int res1 = newTask("Task 1");
    // printf("\ntaskId: %d, %s\n", taskId, tasks[taskId].desc);
    int res2 = newTask("Task 2");
    // printf("\ntaskId: %d, %s\n", taskId, tasks[taskId].desc);

    printList();

    assert_int_equal(res1, 1);
    assert_int_equal(tasks[1].id, 1);
    assert_int_equal(res2, 1);
    assert_int_equal(tasks[2].id, 2);
}

// 4️⃣ Long description does not overflow
static void test_newTask_long_description(void **state) {
    (void)state;
    char longDesc[512];
    for (int i = 0; i < 511; i++) longDesc[i] = 'A';
    longDesc[511] = '\0';

    int res = newTask(longDesc);

    assert_non_null(tasks);
    assert_int_equal(tasks[1].id, 1);
    assert_int_equal(tasks[1].isActive, 1);
    assert_int_equal(strlen(tasks[1].desc), sizeof(tasks[1].desc)-1);  // ensure truncation
}

// main() to run all tests
int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test_setup_teardown(test_newTask_with_description, setup, teardown),
        cmocka_unit_test_setup_teardown(test_newTask_empty_description, setup, teardown),
        cmocka_unit_test_setup_teardown(test_newTask_increments_taskId, setup, teardown),
        cmocka_unit_test_setup_teardown(test_newTask_long_description, setup, teardown),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
