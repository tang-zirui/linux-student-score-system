#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include "student.h"

pid_t child_pid = -1;

void cleanup() {
    if (child_pid > 0) {
        kill(child_pid, SIGTERM);
        waitpid(child_pid, NULL, 0);
    }
}

int main() {
    atexit(cleanup);

    printf("===== 学生成绩管理系统启动 =====\n");
    printf("正在加载本地数据...\n");

    if (load_data() != 0) {
        printf("未检测到历史数据文件，将创建新的成绩档案\n");
    } else {
        printf("数据加载成功，共 %d 条学生记录\n", stu_count);
    }

    child_pid = fork();
    if (child_pid == -1) {
        perror("创建备份子进程失败");
        exit(EXIT_FAILURE);
    }

    if (child_pid == 0) {
        auto_backup_process();
        exit(EXIT_SUCCESS);
    }

    int choice;
    while (1) {
        printf("\n\n================ 主菜单 ================\n");
        printf("  1. 录入学生成绩\n");
        printf("  2. 显示全部成绩列表\n");
        printf("  3. 重新计算平均分\n");
        printf("  4. 按平均分降序排序\n");
        printf("  5. 按学号查询成绩\n");
        printf("  6. 导出成绩报表\n");
        printf("  7. 手动备份数据\n");
        printf("  8. 退出系统\n");
        printf("========================================\n");
        printf("请输入您的选择（1-8）：");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n') {
            }
            printf("\n输入无效，请输入1-8之间的数字！\n");
            continue;
        }

        switch (choice) {
            case 1:
                add_student();
                break;
            case 2:
                show_all();
                break;
            case 3:
                calc_average();
                break;
            case 4:
                sort_by_average();
                break;
            case 5:
                search_by_id();
                break;
            case 6:
                export_report();
                break;
            case 7:
                manual_backup();
                break;
            case 8:
                printf("\n正在保存数据并退出系统...\n");
                save_data();
                exit(EXIT_SUCCESS);
            default:
                printf("\n无效选项，请输入1-8之间的数字！\n");
        }
    }

    return 0;
}
