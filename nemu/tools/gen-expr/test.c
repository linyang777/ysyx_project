#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include"sdb.h"
int main(void)
{
    const char *fname = "/home/linyang/ysyx-workbench/nemu/tools/gen-expr/input.txt";
    FILE *fp = fopen(fname, "r");
    if (!fp) {
        perror("fopen");
        return 1;
    }

    char line[1024];
    int lineno = 0;
    int ok = 0, fail = 0;

    while (fgets(line, sizeof(line), fp)) {
        ++lineno;

        /* 去掉行尾换行符 */
        line[strcspn(line, "\r\n")] = 0;

        /* 用 sscanf 读两个字段：精确值 + 表达式 */
        unsigned long long exact;
        char expr_str[1024];
        if (sscanf(line, "%llu %1023[^\n]", &exact, expr_str) != 2) {
            fprintf(stderr, "第 %d 行格式错误，跳过\n", lineno);
            continue;
        }

        /* 计算表达式 */
        bool success = false;
        long long calc = expr(expr_str,&success);

        /* 比较并输出结果 */
        if ((unsigned long long)calc == exact) {
            ++ok;
        } else {
            ++fail;
            fprintf(stderr,
                    "第 %d 行不一致: 文件=%llu, 计算=%lld, 表达式=%s\n",
                    lineno, exact, calc, expr_str);
        }
    }

    fclose(fp);

    printf("总计 %d 行，一致 %d 行，不一致 %d 行\n",
           ok + fail, ok, fail);
    return 0;
}
