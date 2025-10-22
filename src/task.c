#include "./../inc/task.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>


int newTask(char *description) {
  
  // initializing the list
  if(tasks == NULL) {
    if(initializeList() < 0) {
      fprintf(stderr, "List couldn't be initialized");
      return -1;
    }
  }

  // adding the task into the list
  tasks[taskId].id = taskId;
  if(strlen(description) > 0) {
    strncpy(tasks[taskId].desc, description, sizeof(tasks[taskId].desc)-1);
  }
  else {
    tasks[taskId].desc[sizeof(tasks[taskId].desc)-1] = '\0';
  }
  tasks[taskId].status = fresh;
  tasks[taskId].isActive = 1;
  taskId++;
  printf("%s (ID: %d)\n", "Task added successfully", taskId);
  return 1;
}


int updateTaskDescription(int id, char *description) {
  if(tasks != NULL) {
    if(id < taskId) {
        strncpy(tasks[id].desc, description, sizeof(tasks[id].desc)-1);
        tasks[id].desc[sizeof(tasks[id].desc) - 1] = '\0';
        printf("%s\n", "Task description updated successfully");
        return 0;
    }
    else {
      fprintf(stderr, "Task not found");
      return -2;
    }
  }
  else {
    fprintf(stderr, "There are no tasks");
    return -1;
  }
}

int setTaskStatusPending(int id) {
  if(tasks != NULL) {
    if(id < taskId) {
        tasks[id].status = pending;
        printf("%s\n", "Task status set to pending");
        return 0;
    }
    else {
        fprintf(stderr, "Task not found");
        return -2;
    }
  }
  else {
      fprintf(stderr, "There are no tasks");
      return -1;
  }
}

int setTaskStatusOngoing(int id) {
  if(tasks != NULL) {
    if(id < taskId) {
      tasks[id].status = ongoing;
      printf("%s\n", "Task status set to ongoing");
      return 0;
    }
    else {
        fprintf(stderr, "Task not found");
        return -2;
    }
  }
  else {
      fprintf(stderr, "There are no tasks");
      return -1;
  }
}

int setTaskStatusDone(int id) {
  if(tasks != NULL) {
    if(id < taskId) {
        tasks[id].status = done;
        printf("%s\n", "Task Completed");
        return 0;
    }
    else {
        fprintf(stderr, "Task not found");
        return -2;
    }
  }
  else {
      fprintf(stderr, "There are no tasks");
      return -1;
  }
}

int deleteTask(int id) {
  if(tasks != NULL) {
    if(id < taskId) {
        tasks[id].isActive = 0;
        printf("%s\n", "Task Deleted");
        return 0;
    }
    else {
        return -2;
    }
  }
  else {
      return -1;
  }
}
