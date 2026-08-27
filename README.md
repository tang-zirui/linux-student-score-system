# Linux 学生成绩管理系统

基于 Linux 系统调用实现的命令行学生成绩管理系统。数据以二进制文件持久化，并通过子进程定时自动备份。

**运行环境：Linux。** 程序使用了 `fork`、`open`/`read`/`write`、`kill`、`waitpid` 等 POSIX/Linux 接口，不能在 Windows 上直接编译运行。建议在 Ubuntu、Debian、CentOS 或 WSL 中使用。

## 功能

- 录入学生成绩（学号、姓名、语文/数学/英语）
- 显示全部成绩列表
- 计算个人平均分与班级平均分
- 按平均分降序排序
- 按学号查询
- 导出文本成绩报表
- 手动备份 / 子进程定时自动备份（默认 30 分钟）

## 编译与运行

在 Linux 环境下：

```bash
make
./score_system
```

清理编译产物：

```bash
make clean
```

## 文件说明

| 文件 | 说明 |
| --- | --- |
| `main.c` | 主程序：菜单、`fork` 备份子进程、退出时信号回收 |
| `student.h` | 学生结构体与接口声明 |
| `student_func.c` | 成绩业务逻辑，以及 `open`/`read`/`write` 文件读写 |
| `Makefile` | 编译规则 |
| `score.dat` | 运行后生成的二进制成绩数据（不入库） |
| `backup_YYYYMMDD_HHMMSS.dat` | 备份文件 |
| `score_report.txt` | 导出的文本报表 |

## 用到的 Linux 知识点

- 文件 I/O：`open` / `read` / `write` / `close`
- 进程：`fork`、子进程循环备份
- 信号与回收：`kill(SIGTERM)`、`waitpid`、`atexit`
- 定时：`sleep`
- 工程化：多文件 + Makefile
