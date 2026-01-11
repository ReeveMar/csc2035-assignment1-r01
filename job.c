/*
 * Replace the following string of 0s with your student number
 * 240182656
 */
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "job.h"

/* 
 * DO NOT EDIT the job_new function.
 */
job_t* job_new(pid_t pid, unsigned int id, unsigned int priority, 
    const char* label) {
    return job_set((job_t*) malloc(sizeof(job_t)), pid, id, priority, label);
}

/* 
 * TODO: you must implement this function
 */
job_t* job_copy(job_t* src, job_t* dst) {
    if (job_is_equal(src, dst)) {
        return dst;
    }
    if (src==NULL|| strlen(src->label) != MAX_NAME_SIZE - 1 ){
        return NULL;
    }
    else if (dst == NULL) {
        job_t* dst= job_set((job_t*) malloc(sizeof(job_t)), src->pid, src->id, src->priority, src->label);
        return dst;
    }
    else{
        dst->pid= src->pid;
        dst->id= src->id;
        dst->priority= src->priority;
        strcpy(dst->label, src->label);
        return dst;
    }
    return NULL;
    
}

/* 
 * TODO: you must implement this function
 */
void job_init(job_t* job) {
    if (job){
        job->pid= 0;
        job->id= 0;
        job->priority= 0;
        strcpy(job->label, PAD_STRING);


    }
    
    return;
}

/* 
 * TODO: you must implement this function
 */
bool job_is_equal(job_t* j1, job_t* j2) {
    if (j1== NULL && j2==NULL){
        return true;
    }
    else if (j1== NULL || j2==NULL){
        return false;
    }
    else if (j1->pid== j2->pid && j1->id== j2->id && j1->priority== j2->priority && strcmp(j1->label, j2->label)==0){
        return true;
    }
    
    return false;
}

/*
 * TODO: you must implement this function.
 * Hint:
 * - read the information in job.h about padding and truncation of job
 *      labels
 */
job_t* job_set(job_t* job, pid_t pid, unsigned int id, unsigned int priority,
    const char* label) {
        if (job==NULL){
            return job;
        }
        
        job->pid= pid;
        job->id= id;
        job->priority= priority;
        if (label==NULL){
            strcpy(job->label, PAD_STRING);
      
        }
        else{
            int label_length= strlen(label);
            if (label_length >= MAX_NAME_SIZE) {
                 strncpy(job->label, label, MAX_NAME_SIZE-1);
           
            }
            else if (label_length < MAX_NAME_SIZE) {
                 strcpy(job->label, label);
                 for (int i = label_length; i < MAX_NAME_SIZE - 1; i++) {
                  job->label[i]= '*';
                 }
         
            } 
        }
    job->label[MAX_NAME_SIZE - 1]= '\0';    
    return job;
}

/*
 * TODO: you must implement this function.
 * Hint:
 * - see malloc and calloc system library functions for dynamic allocation, 
 *      and the documentation in job.h for when to do dynamic allocation
 */
char* job_to_str(job_t* job, char* str) {
    if (job != NULL && strlen(job->label)== MAX_NAME_SIZE-1){
        if (str==NULL){
            str=(char*) malloc(JOB_STR_SIZE*sizeof(char));
        }
        snprintf(str, JOB_STR_SIZE, JOB_STR_FMT, job->pid, job->id, job->priority, job->label);
        return str;


    }
    return NULL;
}

/*
 * TODO: you must implement this function.
 * Hint:
 * - see the hint for job_to_str
 */
job_t* str_to_job(char* str, job_t* job) {
    if (str==NULL){
        return NULL;
    }
    bool job_allocated= false;
    if (job==NULL){
        job=(job_t*) malloc(sizeof(job_t));
        job_allocated= true;
    }

    pid_t pid;
    unsigned int id;
    unsigned int priority;
    char* label=NULL;
    label=(char*) malloc(MAX_NAME_SIZE*sizeof(char));

        
    if (sscanf(str,JOB_STR_FMT,&pid,&id,&priority,label)!=4){
        if (job_allocated){
            free(job);
        }
        free(label);
        return NULL;

    }
    else if (strnlen(str,JOB_STR_SIZE)==JOB_STR_SIZE-1 && strlen(label)==MAX_NAME_SIZE-1){
        const char* job_label=label ;
        job=job_set(job,pid,id,priority,job_label);
        free(label);
        return job;
    }
    free(label);
    return NULL;
}

/* 
 * TODO: you must implement this function
 * Hint:
 * - look at the allocation of a job in job_new
 */
void job_delete(job_t* job) {
    if (job != NULL){
        free(job);
    }

    return;
}