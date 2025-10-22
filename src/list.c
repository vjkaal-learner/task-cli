#include "./../inc/task.h"

#include <stdio.h>
#include <stdlib.h>


int list_size = 10;

int taskId = 1;

task* tasks = NULL;

int initializeList() {
    if(tasks == NULL) {
        // printf("%s\n", "tasks is NULL");
        tasks = malloc(list_size * sizeof(task));
        if(tasks == NULL) {
            fprintf(stderr, "Memory couldn't be allocated");
            return -1;
        }
        else {
            for (int i = 1 ; i<= list_size; i++) {
                tasks[i].id = taskId;
                tasks[i].desc[0] = '\0';
            }
            return 1;
        }
    }
    else return 0;
}


int printList() {
    // printf("%d\n", taskId);
    if(tasks != NULL) {
        if(taskId > 1) {
            for( int i=1; i<= taskId; i++ ) {
                if(tasks[i].isActive == 1) {
                    printf("%d %s %d %d\n", tasks[i].id, tasks[i].desc, tasks[i].status, tasks[i].isActive);
                }
            }
            return 0;
        }
        else {
            printf("%s\n", "There are no tasks");
            return -2;
        }
    }
    else {
        printf("%s\n", "List is not initialized");
        return -1;
    }
}

void emptyList() {
    if(tasks) free(tasks);
    tasks = NULL;
    list_size = 10;
    taskId = 1;
    // printf("\nreset taskId: %d\n", taskId);
}