#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <termios.h>

#include "job.h"

static job_t jobs[MAX_JOBS];

void jobs_init(void)
{
    memset(jobs, 0, sizeof(jobs));
}

job_t *job_find(int jid)
{
    for(int i=0;i<MAX_JOBS;i++)
    {
        if(jobs[i].used && jobs[i].jid==jid)
            return &jobs[i];
    }

    return NULL;
}

int job_add(pid_t pgid,const char *cmdline)
{
    for(int i=0;i<MAX_JOBS;i++)
    {
        if(!jobs[i].used)
        {
            jobs[i].used=1;
            jobs[i].jid=i+1;
            jobs[i].pgid=pgid;
            jobs[i].state=RUNNING;

            strncpy(jobs[i].cmdline,
                    cmdline,
                    sizeof(jobs[i].cmdline)-1);

            printf("[%d] %d\n",
                    jobs[i].jid,
                    pgid);

            return jobs[i].jid;
        }
    }

    return -1;
}

void job_remove(job_t *j)
{
    if(j)
        j->used=0;
}

void jobs_print(void)
{
    for(int i=0;i<MAX_JOBS;i++)
    {
        if(jobs[i].used)
        {
            printf("[%d] %-8s %s\n",
                    jobs[i].jid,
                    jobs[i].state==RUNNING?"Running":
                    jobs[i].state==STOPPED?"Stopped":"Done",
                    jobs[i].cmdline);
        }
    }
}
