/*
 * @author: YuZhangWang
 * @date: 2022-02-13 17:30:37
 * @link: https://yuzhang.wang/
 */

#include <stdlib.h>
#include "stdio.h"

#define MAX 5  // 进程数量
#define RR 2   // 时间片大小

// 时间片轮转算法
#include <stdlib.h>
#include "stdio.h"

#define MAX 5  // 进程数量
#define RR 2   // 时间片大小
struct Pro
{
    int Num;
    int ArriveTime;
    int Burst;
    int Rt;  // 记录进程被运行的次数
    struct Pro* Next;
};

int TOTALTIME;  // 记录所有进程的总时间

// 函数声明
struct Pro* CreatList();

void Insert(struct Pro* Head, struct Pro* S);

struct Pro* SearchByAt(struct Pro* Head, int AT);

void Del(struct Pro* P);

int GetCount(struct Pro* Head, int Time);

struct Pro* SearchEnd(struct Pro* Head);

void Move(struct Pro* HeadF, struct Pro* HeadT, int N);

struct Pro* CreatList()  // 创建链表，按照进程的达到时间排列，记录所有进程信息
{
    struct Pro* Head = (struct Pro*)malloc(sizeof(struct Pro));
    Head->Next = NULL;
    struct Pro* S;
    int I;
    TOTALTIME = 0;
    for (I = 0; I < MAX; I++)
    {
        S = (struct Pro*)malloc(sizeof(struct Pro));
        printf("请输入进程名:\n");
        scanf("%d", &(S->Num));
        printf("请输入达到时间\n");
        scanf("%d", &(S->ArriveTime));
        printf("请输入运行时间\n");
        scanf("%d", &(S->Burst));
        TOTALTIME += S->Burst;  // 计算总时间
        S->Rt = 1;              // rt的初始值为1
        S->Next = NULL;
        Insert(Head, S);
    }
    return Head;  // 到达队列中的进程按照到达时间的先后顺序排列
}

void Insert(struct Pro* Head, struct Pro* S)  // 插入节点
{
    struct Pro* P = SearchByAt(Head, S->ArriveTime);
    S->Next = P->Next;
    P->Next = S;
    return;
}

struct Pro* SearchByAt(struct Pro* Head, int AT)  // 查找第一个到达时间大于等于AT的节点，返回其前一个指针
{
    struct Pro *P, *Q;
    P = Head;
    Q = Head->Next;
    while (Q != NULL && Q->ArriveTime <= AT)
    {
        P = Q;
        Q = Q->Next;
    }
    return P;
}

void Del(struct Pro* P)  // 删除p的下一个节点
{
    struct Pro* Tmp;
    Tmp = P->Next;
    P->Next = Tmp->Next;
    free(Tmp);
    return;
}

int GetCount(struct Pro* Head, int Time)  // 产看在time之前到达但未移动到运行队列的进程
{
    int Count = 0;
    struct Pro *S, *T;
    S = Head;
    T = S->Next;
    while (T != NULL && T->ArriveTime <= Time)
    {
        S = T;
        T = T->Next;
        Count++;  // count记录当前时刻到达的进程数
    }
    return Count;
}

struct Pro* SearchEnd(struct Pro* Head)  // 查找并返回循环队列的尾节点的前一个节点
{
    struct Pro *P, *Q;
    P = Head;
    Q = Head->Next;
    while (Q->Next != Head)
    {
        P = Q;
        Q = Q->Next;
    }
    return P;
}

void Move(struct Pro* HeadF, struct Pro* HeadT, int N)  // 将headF后的n个节点移动到循环队列headT中
{
    struct Pro *R, *S, *T;
    S = HeadF;
    T = S->Next;
    R = T;  // r记录要移动的第一个节点
    while (N > 1)
    {
        T = T->Next;
        N--;
    }
    S->Next = T->Next;  // 以上完成从原队列中摘除相关节点，r，t分别为第一个和最后一个节点
    S = SearchEnd(HeadT);
    T->Next = S->Next;
    S->Next = R;
}

void Run(struct Pro* Head)
{
    int Time = 0;   // 记录当前时间
    int Newarrive;  // 新到达进程数
    struct Pro* Runhead = (struct Pro*)malloc(sizeof(struct Pro));
    Runhead->Next = Runhead;  // 创建新的循环链表，存放当前就绪队列中的进程
    struct Pro *P, *Q;
    P = Runhead;
    Q = P->Next;  // q记录当前应当运行的进程
    while (Time <= TOTALTIME)
    {
        Newarrive = GetCount(Head, Time);
        if (Newarrive > 0)
        {
            Move(Head, Runhead, Newarrive);
        }  // 将head后的newarrive个节点移动到runhead队列中
        if (Runhead->Next == Runhead)  // 就绪队列中没有进程
            Time++;
        else if (Q == Runhead)
        {
            P = Q;
            Q = Q->Next;
        }
        else
        {
            printf("进程名%d\n", Q->Num);
            printf("到达时间:%d\n", Q->ArriveTime);
            if (Q->Rt == 1)
                printf("响应时间:%d\n", Time - Q->ArriveTime);
            else
                printf("第%d次开始运行时间：%d\n", Q->Rt, Time);

            if (Q->Burst <= RR)
            {
                Time += Q->Burst;
                printf("第%d次运行结束时间：%d\n", Q->Rt, Time);
                printf("周转时间:%d\n", Time - Q->ArriveTime);
                printf("************************************\n");
                struct Pro* Tmp = Q;
                Q = Q->Next;
                P->Next = Q;
                free(Tmp);
            }
            else  // q->burst>RR
            {
                Time += RR;
                printf("第%d次运行结束时间：%d\n", Q->Rt, Time);
                printf("************************************\n");
                Q->Burst -= RR;
                Q->Rt++;
                P = Q;
                Q = Q->Next;
            }
        }
    }
}

int main(void)
{
    struct Pro* Head = CreatList();
    printf("当前时间片大小为:%d\n", RR);
    Run(Head);
    return 0;
}
