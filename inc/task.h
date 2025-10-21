#include <stdint.h>
#include <stdbool.h>

#ifndef TASK_H
#define TASK_H

extern int taskId;

extern int list_size;

enum status {
    fresh,
    pending,
    ongoing,
    done
};

typedef struct Task {
    uint8_t id;
    char desc[20];

    uint8_t status;
    bool isActive;
} task;

extern task* tasks;

// list methods

int initializeList(); // 1 on initialization, 0 if already 
int printList(); // 1 if tasks, 0 if empty, -1 if undefined
void emptyList();

// task methods

int newTask(char* description); // 1 added; -1 not added
int updateTaskDescription(int id, char* description);
int setTaskStatusPending(int id);
int setTaskStatusOngoing(int id);
int setTaskStatusDone(int id);
void deleteTask(int id);

#endif
