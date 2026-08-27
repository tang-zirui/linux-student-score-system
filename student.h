#ifndef STUDENT_H
#define STUDENT_H

#include <time.h>

#define MAX_STUDENTS 100
#define NAME_LEN 20
#define DATA_FILE "score.dat"
#define BACKUP_INTERVAL 1800  /* 自动备份间隔：30 分钟 */

typedef struct {
    char id[20];
    char name[NAME_LEN];
    float chinese;
    float math;
    float english;
    float average;
} Student;

extern Student students[MAX_STUDENTS];
extern int stu_count;

int load_data();
void save_data();

int add_student();
void show_all();
void calc_average();
void sort_by_average();
void search_by_id();
void export_report();

int backup_file();
void manual_backup();
void auto_backup_process();

#endif
