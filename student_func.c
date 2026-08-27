#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <fcntl.h>
#include <sys/stat.h>
#include "student.h"

Student students[MAX_STUDENTS];
int stu_count = 0;

static void get_backup_filename(char *buf, int len) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buf, len, "backup_%Y%m%d_%H%M%S.dat", t);
}

int backup_file() {
    char backup_name[100];
    get_backup_filename(backup_name, sizeof(backup_name));

    int src_fd = open(DATA_FILE, O_RDONLY);
    if (src_fd == -1) {
        printf("[备份] 数据文件不存在，暂无法备份\n");
        return -1;
    }

    int dst_fd = open(backup_name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dst_fd == -1) {
        printf("[备份] 创建备份文件失败\n");
        close(src_fd);
        return -1;
    }

    char buf[1024];
    ssize_t n;
    while ((n = read(src_fd, buf, sizeof(buf))) > 0) {
        write(dst_fd, buf, n);
    }

    close(src_fd);
    close(dst_fd);
    printf("[备份] 成功生成备份文件：%s\n", backup_name);
    return 0;
}

int load_data() {
    int fd = open(DATA_FILE, O_RDONLY);
    if (fd == -1) {
        stu_count = 0;
        return -1;
    }

    stu_count = 0;
    Student tmp;
    while (read(fd, &tmp, sizeof(Student)) == sizeof(Student)) {
        students[stu_count] = tmp;
        stu_count++;
        if (stu_count >= MAX_STUDENTS) {
            break;
        }
    }
    close(fd);
    return 0;
}

void save_data() {
    int fd = open(DATA_FILE, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        printf("错误：无法写入数据文件\n");
        return;
    }
    write(fd, students, stu_count * sizeof(Student));
    close(fd);
}

int add_student() {
    if (stu_count >= MAX_STUDENTS) {
        printf("学生数量已达上限（%d人），无法继续添加\n", MAX_STUDENTS);
        return -1;
    }

    Student s;
    printf("\n--- 录入学生成绩 ---\n");
    printf("请输入学号：");
    scanf("%s", s.id);
    for (int i = 0; i < stu_count; i++) {
        if (strcmp(students[i].id, s.id) == 0) {
            printf("添加失败：学号 %s 已存在\n", s.id);
            return -1;
        }
    }

    printf("请输入姓名：");
    scanf("%s", s.name);
    printf("请输入语文成绩：");
    scanf("%f", &s.chinese);
    printf("请输入数学成绩：");
    scanf("%f", &s.math);
    printf("请输入英语成绩：");
    scanf("%f", &s.english);

    s.average = (s.chinese + s.math + s.english) / 3.0f;
    students[stu_count++] = s;

    save_data();
    printf("录入成功，数据已自动保存\n");
    return 0;
}

void show_all() {
    if (stu_count == 0) {
        printf("暂无学生成绩数据\n");
        return;
    }

    printf("\n==================== 学生成绩列表 ====================\n");
    printf("%-12s %-10s %8s %8s %8s %8s\n", "学号", "姓名", "语文", "数学", "英语", "平均分");
    printf("------------------------------------------------------\n");
    for (int i = 0; i < stu_count; i++) {
        printf("%-12s %-10s %8.1f %8.1f %8.1f %8.1f\n",
               students[i].id, students[i].name,
               students[i].chinese, students[i].math, students[i].english,
               students[i].average);
    }
    printf("------------------------------------------------------\n");
}

void calc_average() {
    if (stu_count == 0) {
        printf("暂无数据，无法计算平均分\n");
        return;
    }

    float class_total = 0.0f;
    for (int i = 0; i < stu_count; i++) {
        students[i].average = (students[i].chinese + students[i].math + students[i].english) / 3.0f;
        class_total += students[i].average;
    }
    save_data();
    printf("已重新计算所有学生的平均分\n");
    printf("班级总平均分：%.2f 分\n", class_total / stu_count);
}

void sort_by_average() {
    if (stu_count <= 1) {
        printf("数据量不足，无需排序\n");
        return;
    }

    for (int i = 0; i < stu_count - 1; i++) {
        for (int j = 0; j < stu_count - 1 - i; j++) {
            if (students[j].average < students[j + 1].average) {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    save_data();
    printf("已按平均分从高到低排序，结果如下：\n");
    show_all();
}

void search_by_id() {
    if (stu_count == 0) {
        printf("暂无学生数据\n");
        return;
    }

    char id[20];
    printf("请输入要查询的学号：");
    scanf("%s", id);

    for (int i = 0; i < stu_count; i++) {
        if (strcmp(students[i].id, id) == 0) {
            printf("\n--- 查询结果 ---\n");
            printf("学号：%s\n", students[i].id);
            printf("姓名：%s\n", students[i].name);
            printf("语文成绩：%.1f\n", students[i].chinese);
            printf("数学成绩：%.1f\n", students[i].math);
            printf("英语成绩：%.1f\n", students[i].english);
            printf("三科平均分：%.1f\n", students[i].average);
            return;
        }
    }
    printf("未找到学号为 %s 的学生\n", id);
}

void export_report() {
    if (stu_count == 0) {
        printf("暂无数据，无法导出报表\n");
        return;
    }

    FILE *fp = fopen("score_report.txt", "w");
    if (fp == NULL) {
        printf("导出失败：无法创建报表文件\n");
        return;
    }

    time_t now = time(NULL);
    fprintf(fp, "==================== 学生成绩报表 ====================\n");
    fprintf(fp, "导出时间：%s", ctime(&now));
    fprintf(fp, "------------------------------------------------------\n");
    fprintf(fp, "%-12s %-10s %8s %8s %8s %8s\n", "学号", "姓名", "语文", "数学", "英语", "平均分");
    fprintf(fp, "------------------------------------------------------\n");

    float class_avg = 0.0f;
    for (int i = 0; i < stu_count; i++) {
        fprintf(fp, "%-12s %-10s %8.1f %8.1f %8.1f %8.1f\n",
                students[i].id, students[i].name,
                students[i].chinese, students[i].math, students[i].english,
                students[i].average);
        class_avg += students[i].average;
    }
    class_avg /= stu_count;

    fprintf(fp, "------------------------------------------------------\n");
    fprintf(fp, "班级总人数：%d 人\n", stu_count);
    fprintf(fp, "班级平均总分：%.2f 分\n", class_avg);
    fprintf(fp, "======================================================\n");

    fclose(fp);
    printf("报表导出成功，文件名为：score_report.txt\n");
}

void manual_backup() {
    printf("开始手动备份...\n");
    backup_file();
}

void auto_backup_process() {
    while (1) {
        sleep(BACKUP_INTERVAL);
        printf("\n[系统自动备份中...]\n");
        backup_file();
        printf("[自动备份完成，请继续操作]\n");
    }
}
