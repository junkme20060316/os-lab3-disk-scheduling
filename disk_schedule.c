/*========================================================================
 *  实验三  磁盘驱动（移臂）调度算法模拟
 *  实现算法：① FCFS 先来先服务   ② SSTF 最短寻道时间优先
 *           ③ SCAN 单向扫描     ④ C-SCAN 循环扫描（双向）
 *           ⑤ LOOK 电梯调度
 *
 *  磁盘：200 个柱面，编号 0—199
 *  输出：移动臂的访问（移动）顺序 + 移动总柱面数
 *========================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define CYL_NUM   200    /* 柱面总数：0 ~ 199              */
#define REQ_NUM    12    /* 随机生成的请求个数（>=12）     */

/*-------- 全局数据结构说明 ---------------------------------------------
 *  request[]   : 原始请求柱面号序列（FCFS 顺序）
 *  start       : 磁头当前所在柱面号
 *  direction   : 移动方向，1 表示向内(柱面号增大)，0 表示向外(减小)
 *--------------------------------------------------------------------*/
int  request[REQ_NUM];
int  start;
int  direction;

/* 升序排序，供 SCAN / C-SCAN / LOOK 使用 */
int cmp(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

/* 打印一条访问顺序，并累加移动距离后返回总柱面数 */
int print_result(const char *name, int order[], int n) {
    int total = 0, cur = start;
    printf("\n【%s】\n磁头起始位置：%d\n访问顺序：%d", name, start, start);
    for (int i = 0; i < n; i++) {
        printf(" -> %d", order[i]);
        total += abs(order[i] - cur);
        cur = order[i];
    }
    printf("\n移动总柱面数：%d\n", total);
    return total;
}

/*======================= ① FCFS 先来先服务 =======================*/
int FCFS(void) {
    int order[REQ_NUM];
    for (int i = 0; i < REQ_NUM; i++) order[i] = request[i];
    return print_result("FCFS 先来先服务", order, REQ_NUM);
}

/*======================= ② SSTF 最短寻道时间优先 =================*/
int SSTF(void) {
    int order[REQ_NUM], visited[REQ_NUM] = {0}, cur = start;
    for (int k = 0; k < REQ_NUM; k++) {
        int idx = -1, mindist = CYL_NUM + 1;
        for (int i = 0; i < REQ_NUM; i++) {       /* 找距当前磁头最近且未访问的 */
            if (!visited[i] && abs(request[i] - cur) < mindist) {
                mindist = abs(request[i] - cur);
                idx = i;
            }
        }
        visited[idx] = 1;
        order[k] = request[idx];
        cur = request[idx];
    }
    return print_result("SSTF 最短寻道时间优先", order, REQ_NUM);
}

/*======================= ③ SCAN 单向扫描(扫到磁盘边界) ==========
 *  先沿当前方向扫到柱面边界(0 或 199)，再反向扫描其余请求。       */
int SCAN(void) {
    int s[REQ_NUM];
    for (int i = 0; i < REQ_NUM; i++) s[i] = request[i];
    qsort(s, REQ_NUM, sizeof(int), cmp);

    int order[REQ_NUM], n = 0;
    if (direction == 1) {                 /* 向内：先访问 >=start 的 */
        for (int i = 0; i < REQ_NUM; i++) if (s[i] >= start) order[n++] = s[i];
        for (int i = REQ_NUM - 1; i >= 0; i--) if (s[i] < start) order[n++] = s[i];
    } else {                              /* 向外：先访问 <=start 的 */
        for (int i = REQ_NUM - 1; i >= 0; i--) if (s[i] <= start) order[n++] = s[i];
        for (int i = 0; i < REQ_NUM; i++) if (s[i] > start) order[n++] = s[i];
    }
    return print_result("SCAN 单向(往复)扫描", order, n);
}

/*======================= ④ C-SCAN 循环扫描 =====================
 *  沿一个方向扫到底，直接快速返回另一端，再继续同方向扫描。      */
int CSCAN(void) {
    int s[REQ_NUM];
    for (int i = 0; i < REQ_NUM; i++) s[i] = request[i];
    qsort(s, REQ_NUM, sizeof(int), cmp);

    int order[REQ_NUM], n = 0;
    if (direction == 1) {                 /* 向内：先 >=start，再从最小端继续 */
        for (int i = 0; i < REQ_NUM; i++) if (s[i] >= start) order[n++] = s[i];
        for (int i = 0; i < REQ_NUM; i++) if (s[i] < start)  order[n++] = s[i];
    } else {                              /* 向外：先 <=start，再从最大端继续 */
        for (int i = REQ_NUM - 1; i >= 0; i--) if (s[i] <= start) order[n++] = s[i];
        for (int i = REQ_NUM - 1; i >= 0; i--) if (s[i] > start)  order[n++] = s[i];
    }
    return print_result("C-SCAN 循环(双向)扫描", order, n);
}

/*======================= ⑤ LOOK 电梯调度 =======================
 *  与 SCAN 类似，但扫到该方向最后一个请求就立即回头，不到边界。  */
int LOOK(void) {
    int s[REQ_NUM];
    for (int i = 0; i < REQ_NUM; i++) s[i] = request[i];
    qsort(s, REQ_NUM, sizeof(int), cmp);

    int order[REQ_NUM], n = 0;
    if (direction == 1) {
        for (int i = 0; i < REQ_NUM; i++) if (s[i] >= start) order[n++] = s[i];
        for (int i = REQ_NUM - 1; i >= 0; i--) if (s[i] < start) order[n++] = s[i];
    } else {
        for (int i = REQ_NUM - 1; i >= 0; i--) if (s[i] <= start) order[n++] = s[i];
        for (int i = 0; i < REQ_NUM; i++) if (s[i] > start) order[n++] = s[i];
    }
    return print_result("LOOK 电梯调度", order, n);
}

int main(void) {
    int choice;
    srand((unsigned)time(NULL));

    /* 1. 随机生成请求序列 */
    printf("====== 磁盘移臂调度模拟（柱面 0~%d）======\n", CYL_NUM - 1);
    printf("随机生成 %d 个磁盘访问请求：\n", REQ_NUM);
    for (int i = 0; i < REQ_NUM; i++) {
        request[i] = rand() % CYL_NUM;
        printf("%d ", request[i]);
    }
    printf("\n");

    /* 2. 设定磁头当前位置与方向 */
    printf("请输入磁头当前柱面号(0~%d)：", CYL_NUM - 1);
    scanf("%d", &start);
    printf("请输入移动方向(1=向内/柱面号增大, 0=向外/柱面号减小)：");
    scanf("%d", &direction);

    /* 3. 选择算法 */
    while (1) {
        printf("\n--------- 请选择算法 ---------\n");
        printf(" 1. FCFS 先来先服务\n");
        printf(" 2. SSTF 最短寻道时间优先\n");
        printf(" 3. SCAN 单向(往复)扫描\n");
        printf(" 4. C-SCAN 循环扫描\n");
        printf(" 5. LOOK 电梯调度\n");
        printf(" 6. 全部执行并比较\n");
        printf(" 0. 退出\n");
        printf("请输入序号：");
        scanf("%d", &choice);

        if (choice == 0) break;
        switch (choice) {
            case 1: FCFS();  break;
            case 2: SSTF();  break;
            case 3: SCAN();  break;
            case 4: CSCAN(); break;
            case 5: LOOK();  break;
            case 6: {
                int a = FCFS(), b = SSTF(), c = SCAN(), d = CSCAN(), e = LOOK();
                printf("\n========== 移动总柱面数比较 ==========\n");
                printf("FCFS=%d  SSTF=%d  SCAN=%d  C-SCAN=%d  LOOK=%d\n",
                       a, b, c, d, e);
                break;
            }
            default: printf("输入有误！\n");
        }
    }
    printf("程序结束。\n");
    return 0;
}
