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
  tasks[taskId].status = pending;
  tasks[taskId].isActive = 1;
  taskId++;
  
  return 1;
}


void updateTaskDescription(int id, char *description) {
  if(tasks != NULL) {
    if(id < taskId) {
      if(strlen(description) > 0) {
        strncpy(tasks[taskId].desc, description, sizeof(tasks[taskId].desc)-1);
      }
      else {
        tasks[taskId].desc[sizeof(tasks[taskId].desc)-1] = '\0';
      }
    }
    else {
      fprintf(stderr, "Task not found");
    }
  }
  else {
    fprintf(stderr, "There are no tasks");
  }
}

int setTaskStatusPending(int id) {
  if(tasks != NULL) {
    if(id < taskId) {
        tasks[id].status = pending;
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

void deleteTask(int id) {
  if(tasks != NULL && id < taskId) {
    tasks[id].isActive = 0;
  }
}