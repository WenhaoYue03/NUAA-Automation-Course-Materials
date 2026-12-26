#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SLNODE struct SLNodeType

SLNODE {
    int data;          // 数据域
    SLNODE* next;     // 指向下一个节点的指针
};

// 初始化头节点
SLNODE* InitSL(void) {
    SLNODE* HEAD;
    HEAD = (SLNODE*)malloc(sizeof(SLNODE));
    HEAD->next = NULL; // 初始化头节点的next指针为空
    return HEAD;
}

// 从用户输入获取数据
int get_data() {
    int data;
    scanf("%d", &data);
    return data;
}

// 创建链表，尾插法，输入-1结束
SLNODE* Create_LinkList_R() {
    SLNODE* h, * r, * p;
    int x;
    h = InitSL(); // 初始化链表
    r = h;        // r 用于指向链表的最后一个节点
    x = get_data();
    while (x != -1) { // 输入-1结束
        p = (SLNODE*)malloc(sizeof(SLNODE)); // 创建新节点
        p->data = x; // 设置数据
        r->next = p; // 将新节点链接到链表
        r = p;       // 更新r为新节点
        x = get_data(); // 继续获取输入
    }
    r->next = NULL; // 确保链表末尾指向NULL
    return h;
}

// 在链表的第i个位置插入数据x
int Insert_LinkList(SLNODE* h, int i, int x) {
    SLNODE* s;
    int j = 0;
    while (h != NULL && j < i - 1) { // 找到插入位置的前一个节点
        h = h->next;
        j++;
    }
    if (h == NULL || j != i - 1) // 检查位置是否合法
        return 0; // 插入失败
    else {
        s = (SLNODE*)malloc(sizeof(SLNODE)); // 创建新节点
        s->data = x; // 设置数据
        s->next = h->next; // 新节点指向插入位置的下一个节点
        h->next = s; // 将新节点链接到链表
        return 1; // 插入成功
    }
}

// 删除链表中第i个位置的节点
int Delete_LinkList(SLNODE* h, int i) {
    SLNODE* p, * q;
    q = h; // q 用于寻找要删除的节点的前一个节点
    int j = 0;
    while (q->next != NULL && j < i - 1) { // 找到删除位置的前一个节点
        q = q->next;
        j++;
    }
    if (q->next == NULL || j != i - 1) // 检查位置是否合法
        return -1; // 删除失败
    else {
        p = q->next; // p 指向要删除的节点
        q->next = p->next; // 跳过要删除的节点
        free(p); // 释放内存
        return 0; // 删除成功
    }
}

// 遍历并打印链表中的所有数据
void Display_LinkList(SLNODE* h) {
    h = h->next; // 跳过头节点
    if (h == NULL) {
        printf("链表为空\n");
        return;
    }
    while (h != NULL) {
        printf("%d ", h->data); // 打印数据
        h = h->next; // 移动到下一个节点
    }
    printf("\n");
}

// 打印当前时间
void PrintCurrentTime() {
    time_t rawtime;
    struct tm* timeinfo;

    time(&rawtime);
    timeinfo = localtime(&rawtime);
    printf("%s", asctime(timeinfo)); // 打印当前时间
}

// 释放链表的所有节点内存
void FreeLinkList(SLNODE* h) {
    SLNODE* temp;
    while (h != NULL) {
        temp = h; // 保存当前节点
        h = h->next; // 移动到下一个节点
        free(temp); // 释放当前节点
    }
}

int main() {
    SLNODE* h = NULL; // 声明并初始化链表头
    int i, x, choice;
    printf("程序名称: 实验二.链表的基本操作 \n学号: XXXXXXXXX\n作者: 匿名\n");
    printf("====================\n");

    // 程序开始时间
    printf("程序开始时间: ");
    PrintCurrentTime();

    while (1) {
        printf("菜单：\n");
        printf("1. 创建链表\n");
        printf("2. 向链表中插入数据\n");
        printf("3. 删除链表中的元素\n");
        printf("4. 退出主程序\n");

        int result = scanf("%d", &choice);
        if (result != 1) {
            printf("无效的输入，请输入一个数字：\n");
            while (getchar() != '\n'); // 清空输入缓冲区
            continue; // 跳过本次循环
        }

        switch (choice) {
        case 1:
            printf("请输入创建的链表值(-1中止输入)\n");
            h = Create_LinkList_R();
            if (h->next == NULL) {
                printf("链表为空，创建失败\n");
            } else {
                printf("创建成功\n");
                Display_LinkList(h);
            }
            break;
        case 2:
            printf("请输入需要插入的位置\n");
            result = scanf("%d", &i);
            if (result != 1) {
                printf("无效的输入，请输入一个数字：\n");
                while (getchar() != '\n'); // 清空输入缓冲区
                break;
            }
            printf("请输入需要插入的数据\n");
            result = scanf("%d", &x);
            if (result != 1) {
                printf("无效的输入，请输入一个数字：\n");
                while (getchar() != '\n'); // 清空输入缓冲区
                break;
            }

            if (Insert_LinkList(h, i, x) == 0) {
                printf("需要插入的位置不存在\n");
            } else {
                printf("插入成功\n");
            }
            printf("插入数据后的链表为：\n");
            Display_LinkList(h);
            break;
        case 3:
            printf("请输入想要删除的位置\n");
            result = scanf("%d", &i);
            if (result != 1) {
                printf("无效的输入，请输入一个数字：\n");
                while (getchar() != '\n'); // 清空输入缓冲区
                break;
            }
            if (Delete_LinkList(h, i) == -1) {
                printf("删除位置不合法\n");
            } else {
                printf("删除成功\n");
            }
            printf("删除数据后的链表为：\n");
            Display_LinkList(h);
            break;
        case 4:
            printf("程序结束时间: ");
            PrintCurrentTime();
            FreeLinkList(h); // 释放整个链表
            printf("程序已退出\n");
            getchar(); // 清除缓冲区中的换行符
            getchar(); // 等待用户按回车
            exit(0);
            break;
        default:
            printf("无效的数字，请重新输入\n");
        }
    }
    return 0;
}
