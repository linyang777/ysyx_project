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

#include <common.h>
#include "/home/linyang/ysyx-workbench/nemu/src/monitor/sdb/sdb.h"
void init_monitor(int, char *[]);
void am_init_monitor();
void engine_start();
int is_exit_status_bad();

int main(int argc, char *argv[]) {
  /* Initialize the monitor. */
#ifdef CONFIG_TARGET_AM
  am_init_monitor();
#else
  init_monitor(argc, argv);
#endif
//在这里实现自动化测试expr？
	FILE* fp;
	fp = fopen("/home/linyang/ysyx-workbench/nemu/tools/gen-expr/input","r");
	assert(fp!=NULL && "open file fail");
	char line[1024]={};
	while(1){
		if(fgets(line,sizeof(line),fp)==NULL)
			break;
		line[strcspn(line,"\n")]='\0';
		char part1[256],part2[256];
		if(sscanf(line,"%255s %255s",part1,part2)==2){//已经实现‘ ’了
			bool success = false;
			word_t value = expr(part2,&success);
			word_t value0 = atoi(part1);
			printf("the right value is:%u;the expr value is:%u\n",value0,value);
		}
	}

  /* Start engine. */
  engine_start();

  return is_exit_status_bad();
}
