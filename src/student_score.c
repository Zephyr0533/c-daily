/*
 * 文件名：student_score.c
 * 项目：学生成绩管理系统（单文件、命令行、CSV 存储）
 * ==================== 需求 ====================
 * 启动：加载 students.csv；不存在则空数据；坏行跳过并提示行号
 * 退出：自动保存，释放内存
 * 菜单：1添加 2删除 3修改 4按学号查 5按姓名查
 *       6显示全部 7排序 8统计 9保存 0退出
 * 输入：统一 fgets 整行读取，再解析；非法输入不能死循环
 *
 * ==================== 数据 ====================
 * Student: id, name, c, math, english
 * StudentArray: Student *items; size_t size, capacity;
 * 派生：总分、平均分、及格率（不存储）
 * 约束：学号唯一非空；姓名非空不含逗号；成绩 0~100
 *
 * ==================== 必须处理 ====================
 * [ ] 空数组增删改查统计
 * [ ] 重复学号、学号不存在
 * [ ] 删除第一个/最后一个/中间元素
 * [ ] 非法成绩、空输入、超长输入
 * [ ] 文件不存在、空文件、坏 CSV 行
 * [ ] realloc 用临时指针
 * [ ] 字符串用 snprintf，不 strcpy
 * [ ] 排序交换整个 Student
 *
 * ==================== 完成顺序 ====================
 * 骨架菜单 -> 动态数组 -> 添加/显示 -> 查删改
 * -> 排序统计 -> CSV 保存加载 -> 输入健壮性 -> 测试收尾
 *
 * ==================== 验收 ====================
 * [ ] 编译无 warning
 * [ ] 乱输入不崩
 * [ ] 增删改查正确
 * [ ] 排序统计正确
 * [ ] 重启后数据还在
 * [ ] 坏 CSV 不崩
 * [ ] AddressSanitizer 无报错
 */

/* ==================== 1. 头文件与常量 ==================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
/* ==================== 2. 数据结构 ==================== */
#define ID_LEN 20
#define NAME_LEN 50

typedef struct Student {
    char id[ID_LEN];
    char name[NAME_LEN];
    int c;
    int math;
    int english;
} Student;

typedef struct StudentNode {
    Student data;
    struct StudentNode* next;
} StudentNode;

StudentNode head;

/* ==================== 3. 工具函数 ==================== */
/**
 * @brief 尾部添加学生节点
 * 
 * @param data 
 */
void TailAdd(Student* data) {
    StudentNode* temp1 = (StudentNode*)malloc(sizeof(StudentNode));
    if (temp1 == NULL) {
        printf("malloc failed\n");
        return;
    }
    StudentNode* temp2;
    temp2 = &head;
    while (temp2->next != NULL) {
        temp2 = temp2->next;
    }
    temp1->data = *data;
    temp1->next = NULL;
    temp2->next = temp1;
}

/**
 * @brief 根据学号删除学生节点
 * 
 * @param id 
 */
void DeleteById(const char* id) {
    StudentNode* temp1 = &head;
    StudentNode* temp2 = head.next;
    while (temp2 != NULL) {
        if (strcmp(temp2->data.id, id) == 0) {
            temp1->next = temp2->next;
            free(temp2);
            return;
        }
        temp1 = temp2;
        temp2 = temp2->next;
    }
}

void DeleteByName(const char* name) {
    StudentNode* temp1 = &head;
    StudentNode* temp2 = head.next;
    while (temp2 != NULL) {
        if (strcmp(temp2->data.name, name) == 0) {
            temp1->next = temp2->next;
            free(temp2);
            return;
        }
        temp1 = temp2;
        temp2 = temp2->next;
    }
}

/**
 * @brief 打印所有学生信息
 * 
 */
void PrintAll() {
    StudentNode* temp = head.next;
    while (temp != NULL) {
        printf("ID: %s, Name: %s, C: %d, Math: %d, English: %d\n",
               temp->data.id, temp->data.name, temp->data.c,
               temp->data.math, temp->data.english);
        temp = temp->next;
    }
}

/**
 * @brief 根据学号打印学生信息
 * 
 * @param id 
 */
void PrintById(const char* id) {
    StudentNode* temp = head.next;
    while (temp != NULL) {
        if (strcmp(temp->data.id, id) == 0) {
            printf("ID: %s, Name: %s, C: %d, Math: %d, English: %d\n",
                   temp->data.id, temp->data.name, temp->data.c,
                   temp->data.math, temp->data.english);
            return;
        }
        temp = temp->next;
    }
    printf("Student with ID %s not found.\n", id);
}

/**
 * @brief 释放所有学生节点
 * 
 */
void FreeAll() {
    StudentNode* temp = head.next;
    while (temp != NULL) {
        StudentNode* to_free = temp;
        temp = temp->next;
        free(to_free);
    }
    head.next = NULL;
}

/* ==================== 4. 学生业务逻辑 ==================== */
void AddStudent(){
    Student new_student;
    printf("Enter student ID: ");
    fgets(new_student.id, ID_LEN, stdin);
    new_student.id[strcspn(new_student.id, "\n")] = 0;

    printf("Enter student name: ");
    fgets(new_student.name, NAME_LEN, stdin);
    new_student.name[strcspn(new_student.name, "\n")] = 0;

    printf("Enter C score: ");
    scanf("%d", &new_student.c);
    printf("Enter Math score: ");
    scanf("%d", &new_student.math);
    printf("Enter English score: ");
    scanf("%d", &new_student.english);
    while (getchar() != '\n'); // 清空输入缓冲区

    TailAdd(&new_student);
}

void DeleteStudentById() {
    char id[ID_LEN];
    printf("Enter student ID to delete: ");
    fgets(id, ID_LEN, stdin);
    id[strcspn(id, "\n")] = 0;

    DeleteById(id);
}

void DeleteStudentByName() {
    char name[NAME_LEN];
    printf("Enter student name to delete: ");
    fgets(name, NAME_LEN, stdin);
    name[strcspn(name, "\n")] = 0;

    DeleteByName(name);
}
/**
 * @brief 根据学号修改学生信息
 * 
 */
void ModifyStudentById() {
    char id[ID_LEN];
    printf("Enter student ID to modify: ");
    fgets(id, ID_LEN, stdin);
    id[strcspn(id, "\n")] = 0;

    StudentNode* temp = head.next;
    while (temp != NULL) {
        if (strcmp(temp->data.id, id) == 0) {
            printf("Enter new name: ");
            fgets(temp->data.name, NAME_LEN, stdin);
            temp->data.name[strcspn(temp->data.name, "\n")] = 0;

            printf("Enter new C score: ");
            scanf("%d", &temp->data.c);
            printf("Enter new Math score: ");
            scanf("%d", &temp->data.math);
            printf("Enter new English score: ");
            scanf("%d", &temp->data.english);
            while (getchar() != '\n'); // 清空输入缓冲区
            return;
        }
        temp = temp->next;
    }
    printf("Student with ID %s not found.\n", id);
}

/**
 * @brief 根据学号查询学生信息
 * 
 */
void QueryStudentById() {
    char id[ID_LEN];
    printf("Enter student ID to query: ");
    fgets(id, ID_LEN, stdin);
    id[strcspn(id, "\n")] = 0;

    PrintById(id);
}

void QueryStudentByName() {
    char name[NAME_LEN];
    printf("Enter student name to query: ");
    fgets(name, NAME_LEN, stdin);
    name[strcspn(name, "\n")] = 0;

    StudentNode* temp = head.next;
    while (temp != NULL) {
        if (strcmp(temp->data.name, name) == 0) {
            printf("ID: %s, Name: %s, C: %d, Math: %d, English: %d\n",
                   temp->data.id, temp->data.name, temp->data.c,
                   temp->data.math, temp->data.english);
            return;
        }
        temp = temp->next;
    }
    printf("Student with name %s not found.\n", name);
}
/* ==================== 5. 文件存储 ==================== */
/* ==================== 6. 界面与输入 ==================== */
static void ShowTitle(const char *title) {
    printf("\n----- %s -----\n", title);
}
static void PrintMenu(void) {
    printf("\n========== 学生成绩管理系统 ==========\n");
    printf("1. 添加学生\n");
    printf("2. 删除学生\n");
    printf("3. 修改学生\n");
    printf("4. 按学号查询\n");
    printf("5. 按姓名查询\n");
    printf("6. 显示全部学生\n");
    printf("7. 排序\n");
    printf("8. 统计信息\n");
    printf("9. 保存到文件\n");
    printf("0. 退出\n");
    printf("=====================================\n");
    printf("请选择：");
}
/* ==================== 7. main ==================== */

void ClearScreen(void) {
    system("cls");
}

/* 清掉当前行剩余字符，防 scanf 残留 */
static void FlushInputLine(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard */
    }
}

/* 暂停，按回车继续 */
static void Pause(void) {
    printf("\n按回车返回菜单...");
    FlushInputLine();
}

int main(void) {
    SetConsoleOutputCP(65001);   // 控制台切到 UTF-8
    SetConsoleCP(65001);

    int running = 1;
    while (running) {
        ClearScreen();
        printf("\n========== 测试菜单 ==========\n");
        printf("1. 添加学生\n");
        printf("2. 按学号删除\n");
        printf("3. 按姓名删除\n");
        printf("4. 按学号查询\n");
        printf("5. 按姓名查询\n");
        printf("6. 按学号修改\n");
        printf("7. 显示全部\n");
        printf("0. 退出\n");
        printf("==============================\n");
        printf("请选择：");

        int choice = -1;
        if (scanf("%d", &choice) != 1) {
            FlushInputLine();
            printf("[错误] 请输入数字\n");
            Pause();
            continue;
        }
        FlushInputLine();   /* 清掉菜单输入后的换行 */

        switch (choice) {
            case 1: AddStudent();          Pause(); break;
            case 2: DeleteStudentById();   Pause(); break;
            case 3: DeleteStudentByName(); Pause(); break;
            case 4: QueryStudentById();    Pause(); break;
            case 5: QueryStudentByName();  Pause(); break;
            case 6: ModifyStudentById();   Pause(); break;
            case 7: PrintAll();            Pause(); break;
            case 0:
                printf("[提示] 退出\n");
                running = 0;
                break;
            default:
                printf("[错误] 无效选项\n");
                Pause();
                break;
        }
    }

    FreeAll();
    return 0;
}