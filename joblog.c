/*
 * Replace the following string of 0s with your student number
 * 240182656
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>
#include "joblog.h"

/* 
 * DO NOT EDIT the new_log_name function. It is a private helper 
 * function provided for you to create a log name from a process 
 * descriptor for use when reading, writing and deleting a log file.
 * 
 * You must work out what the function does in order to use it properly
 * and to clean up after use.
 */
static char* new_log_name(proc_t* proc) {
    static char* joblog_name_fmt = "%s/%.31s%07d.txt";
                                // string format for the name of a log file
                                // declared static to have only one instance

    if (!proc){
        return NULL;
    }

    char* log_name;
            
    asprintf(&log_name, joblog_name_fmt, JOBLOG_PATH, proc->type_label,
        proc->id);

    return log_name;
}

/* 
 * DO NOT EDIT the joblog_init function that sets up the log directory 
 * if it does not already exist.
 */
int joblog_init(proc_t* proc) {
    if (!proc) {
        errno = EINVAL;
        return -1;
    }
        
    int r = 0;
    if (proc->is_init) {
        struct stat sb;
    
        if (stat(JOBLOG_PATH, &sb) != 0) {
            errno = 0;
            r = mkdir(JOBLOG_PATH, 0777);
        }  else if (!S_ISDIR(sb.st_mode)) {
            unlink(JOBLOG_PATH);
            errno = 0;
            r = mkdir(JOBLOG_PATH, 0777);
        }
    }

    joblog_delete(proc);    // in case log exists for proc
    
    return r;
}

/* 
 * TODO: you must implement this function.
 * Hints:
 * - you have to go to the beginning of the line represented
 *      by entry_num to read the required entry
 * - see job.h for a function to create a job from its string representation
 */
job_t* joblog_read(proc_t* proc, int entry_num, job_t* job) {
    int saved_errno= errno;
    if (!proc || entry_num<0){
        return NULL;
    }
    
    char* log=new_log_name(proc);
    
    if (!log){
        return NULL;
    }
    int line=0;
    if(access(log,F_OK)!=0){
        free(log);
        errno= saved_errno;
        return NULL;
    }
    FILE* file=fopen(log,"r");
   
    char buf[JOB_STR_SIZE];
    char* targetLine=NULL;
    while(fgets(buf, sizeof(buf),file )){
        buf[strcspn(buf, "\r\n")] = '\0';

        if (buf[0]=='\0'){
            continue;
        }
        if(line==entry_num){
            targetLine=strdup(buf);
            break;
        }
        line++;

    }
    fclose(file);
    if (!targetLine){
        free(log);
        return NULL;
    }
    if (!job){
        job=(job_t*) malloc(sizeof(job_t));
    }
    job=str_to_job(targetLine,job);
    if (job){
        free(targetLine);
        free(log);
        return job;

    }

    free(targetLine);
    free(log);
    return NULL;

}

/* 
 * TODO: you must implement this function.
 * Hints:
 * - remember new entries are appended to a log file
 * - see the hint for joblog_read
 */
void joblog_write(proc_t* proc, job_t* job) {
    char* jobString=job_to_str(job,NULL);
    char* logName=new_log_name(proc);
    if (!proc || !job || !logName || !jobString){
        free(logName);
        free(jobString);
        return;
    }
    FILE* f=fopen(logName,"a");
    if (!f){
        free(logName);
        free(jobString);
        return;
    }
    char* fullString=(char*) malloc(strlen(jobString)+2);
    strcpy(fullString,jobString);
    strcat(fullString,"\n");
    fprintf(f,"%s",fullString);
    fclose(f);
    free(logName);
    free(fullString);
    free(jobString);
    return;
}

/* 
 * TODO: you must implement this function.
 */
void joblog_delete(proc_t* proc) {
    if (!proc){
        return;
    }
    char* logName=new_log_name(proc);
    if (!logName){
        return;
    }
    remove(logName);
    free(logName);
    return;
}