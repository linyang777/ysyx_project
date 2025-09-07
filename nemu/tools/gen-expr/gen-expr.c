/***************************************************************************************
* Copyright (c) 2014-2024 Zihao Yu, Nanjing University
*
* NEMU is licensed under Mulan PSL v2.
* You can use this software according to the terms and conditions of the Mulan PSL v2.
* You may obtain a copy of Mulan PSL v2 at:
*          http://license.coscl.org.cn/MulanPSL2
*
* THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
* EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
* MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
*
* See the Mulan PSL v2 for more details.
***************************************************************************************/

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>
#include <string.h>
#define MAX_DEPTH 20//设置递归深度，避免生成太复杂的表达式
// this should be enough
static char buf[65536] = {};
static char code_buf[65536 + 128] = {}; // a little larger than `buf`
static char *code_format =
"#include <stdio.h>\n"
"int main() { "
"  unsigned result = %s; "
"  printf(\"%%u\", result); "
"  return 0; "
"}";
//待实现
static inline uint32_t choose(uint32_t n)//choose函数实现
{
    /* 如果 n 为 0 或 1，直接返回 0 */
    if (n <= 1) return 0;

    /* RAND_MAX 可能 < n，为避免取模偏差，用高位截断法 */
    uint32_t x, limit = RAND_MAX - (RAND_MAX % n);
    do {
        x = (uint32_t)rand();
    } while (x >= limit);
    return x % n;
}
static char gen_num()
{
	return '1' + choose(9);
}
static char gen_op()
{
	const char ops[]="+-*/";
	return ops[choose(4)];
}
/* 追加一个字符到 buf */
static void gen(char c)
{
    size_t len = strlen(buf);
    if (len < sizeof(buf) - 1) {      /* 留两个位置：字符+空格 */
		buf[len] = c;
		buf[len + 1] = '\0';
     }
}
static void gen_rand_expr(int depth) {
	if(depth==0) 
	{
		gen(gen_num());
		return;
	}
	switch(choose(3))
	{
		case 0:
			if (strlen(buf) && buf[strlen(buf)-1] ==')') {
				gen(gen_op());
			}
			gen(gen_num());
			break;
		case 1:
			if (strlen(buf) && buf[strlen(buf)-1] >= '0' && buf[strlen(buf)-1] <= '9'|| buf[strlen(buf)-1]==')') {
				gen(gen_op());
			}
			gen('(');
			gen_rand_expr(depth-1);
			gen(')');
			break;
		default://避免)1这种情况，以及/0的情况
			gen_rand_expr(depth-1);
			char op=gen_op();
			if(op=='/'){
				gen('/');
				gen(gen_num());
			}
			else{
				gen(op);
			}
			gen_rand_expr(depth-1);
			break;
	}
}

int main(int argc, char *argv[]) {
  int seed = time(0);
  srand(seed);
  int loop = 1;
  if (argc > 1) {
    sscanf(argv[1], "%d", &loop);
  }
  int i;
  for (i = 0; i < loop; i ++) {
	memset(buf,0,sizeof(buf));//每次循环都清零
    gen_rand_expr(MAX_DEPTH);

    sprintf(code_buf, code_format, buf);

    FILE *fp = fopen("/tmp/.code.c", "w");
    assert(fp != NULL);
    fputs(code_buf, fp);//把buf内容写入.code.c
    fclose(fp);

    int ret = system("gcc /tmp/.code.c -o /tmp/.expr");//启动shell命令生成可执行文件.expr
    if (ret != 0) continue;

    fp = popen("/tmp/.expr", "r");//读取标准输出流
    assert(fp != NULL);

    int result;
    ret = fscanf(fp, "%d", &result);//把结果赋值给result
    pclose(fp);

    printf("%u %s\n", result, buf);
  }
  return 0;
}
