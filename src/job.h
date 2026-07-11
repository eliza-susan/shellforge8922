#ifndef JOB_H
#define JOB_H

#include <sys/types.h>

#define MAX_JOBS 64

typedef enum {
    RUNNING,
    STOPPED,
    DONE
} job_state_t;

typedef struct {
    int jid;                    /* Job number */
    pid_t pgid;                 /* Process group ID */
    char cmdline[256];
    job_state_t state;
    int used;
} job_t;

void jobs_init(void);

job_t *job_find(int jid);

int job_add(pid_t pgid, const char *cmdline);

void job_remove(job_t *j);

void jobs_print(void);

int builtin_fg(int jobno);

#endif
