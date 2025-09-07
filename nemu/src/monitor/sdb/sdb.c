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

#include <isa.h>
#include <cpu/cpu.h>
#include <readline/readline.h>
#include <readline/history.h>
#include "sdb.h"
#include "watchpoint.h"
#include <memory/vaddr.h>
#include<stdio.h>
static int is_batch_mode = false;

void init_regex();
void init_wp_pool();

/* We use the `readline' library to provide more flexibility to read from stdin. */
static char* rl_gets() {
  static char *line_read = NULL;

  if (line_read) {
    free(line_read);
    line_read = NULL;
  }

  line_read = readline("(nemu) ");

  if (line_read && *line_read) {
    add_history(line_read);
  }

  return line_read;
}

static int cmd_c(char *args) {
  cpu_exec(-1);
  return 0;
}


static int cmd_q(char *args) {
  nemu_state.state=NEMU_QUIT;
  return -1;
}

static int cmd_help(char *args);
static int cmd_si(char *args);
static int cmd_info(char *args);
static int cmd_x(char *args);
static int cmd_p(char *args);
static int cmd_w(char *args);
static int cmd_d(char *args);

static struct {
  const char *name;
  const char *description;
  int (*handler) (char *);
} cmd_table [] = {
  { "help", "Display information about all supported commands", cmd_help },
  { "c", "Continue the execution of the program", cmd_c },
  { "q", "Exit NEMU", cmd_q },

  /* TODO: Add more commands */
  {"si","let the program excute N instructions, then suspend the excution.if N is not given, the default value is 1",cmd_si},
  {"info","print the state of program;'r'->print the register state, 'w'->print the watchpoint infomation",cmd_info},
  {"x","work out the value of EXPR, and make it as the head_address of memory, input consecutive N *4_bytes using hex",cmd_x},
  {"p","work out the value of EXPR",cmd_p},
  {"w","set watchpoint",cmd_w},
  {"d","delete the NO.N watchpoint",cmd_d}

};

#define NR_CMD ARRLEN(cmd_table)//定义一个宏，表示总共的命令数量

static int cmd_help(char *args) {
  /* extract the first argument */
  char *arg = strtok(NULL, " ");
  int i;

  if (arg == NULL) {
    /* no argument given */
    for (i = 0; i < NR_CMD; i ++) {
      printf("%s - %s\n", cmd_table[i].name, cmd_table[i].description);
    }
  }
  else {
    for (i = 0; i < NR_CMD; i ++) {
      if (strcmp(arg, cmd_table[i].name) == 0) {
        printf("%s - %s\n", cmd_table[i].name, cmd_table[i].description);
        return 0;
      }
    }
    printf("Unknown command '%s'\n", arg);
  }
  return 0;
}
//编写si命令
static int cmd_si(char *args){
	char *arg=strtok(NULL," ");
	if(arg==NULL){
		cpu_exec(1);
	}
	else{
		int N=atoi(arg);
		cpu_exec(N);
		printf("Step excute N = %s\n",arg);
	}
	return 0;	
}
//编写打印函数
static int cmd_info(char* args){
	char *arg=strtok(NULL," ");
	if(strcmp(arg,"r")==0){
		isa_reg_display();//相关API在对应系统的文件夹里！！！	
	}
	if(strcmp(arg,"w")==0){
		//打印监视点信息
		display_wp();
	}
	return 0;
}
//编写内存扫描
static int cmd_x(char* args){//简化版本，默认expr为16进制数
	char* arg1=strtok(NULL," ");
	int len = atoi(arg1);
	char* arg2=strtok(NULL," ");
	vaddr_t base_addr = strtol(arg2,NULL,16);//得到以16进制表示的地址，NULL：不关心转换停在那，也不用返回
	for(int i=0;i<len;)
	{
		printf(ANSI_FMT("0x%08x: ",ANSI_FG_BLUE),base_addr);
		for(int j=0;i<len && j<4;i++,j++)
		{
			word_t data = vaddr_read(base_addr,4);
			printf("0x%08x\t",data);
			base_addr +=4;
		}
		printf("\n");
	}
	return 0;
}
//编写表达式求职
static int cmd_p(char* args){
	char* arg = strtok(NULL," ");
	if(arg==NULL){
		printf("Please give an expression!\n");
	}
	else{
		bool success = false;
		word_t result = expr(arg,&success);
		if(success){
			printf("Result = %ld\n",(long int)result);
		}
		else{
			printf("Error expression!\n");
		}
	}
	return 0;
}
//创建一个新的watchpoint
static int cmd_w(char* args){
	char* EXPR = strtok(NULL," ");
	WP* watchpoint = new_wp();
	snprintf(watchpoint->EXPR, sizeof(watchpoint->EXPR), "%s", EXPR);
	if(strcmp(watchpoint->EXPR,EXPR) != 0)//测试写入监视点的值与给定值是否相同
	{
		printf("the given expression is %s, but the written expression is %s\n",EXPR,watchpoint->EXPR);
		assert(0);
	}
	bool success = false;
	watchpoint->value = expr(EXPR,&success);//只要不改动，就一直保存一开始打点时的值
	assert(success == true && "Fail to write in the value");
	return 0;
}

//删除序号为d的监视点
static int cmd_d(char* args){
	char* arg = strtok(NULL," ");
	int num=atoi(arg);
	//bool success = false;
	free_wp(num);
	//assert(success==true && "Delete wp error!");
	return 0;
}




void sdb_set_batch_mode() {
  is_batch_mode = true;
}

void sdb_mainloop() {
  if (is_batch_mode) {
    cmd_c(NULL);
    return;
  }

  for (char *str; (str = rl_gets()) != NULL; ) {
    char *str_end = str + strlen(str);

    /* extract the first token as the command */
    char *cmd = strtok(str, " ");
    if (cmd == NULL) { continue; }

    /* treat the remaining string as the arguments,
     * which may need further parsing
     */
    char *args = cmd + strlen(cmd) + 1;
    if (args >= str_end) {
      args = NULL;
    }

#ifdef CONFIG_DEVICE
    extern void sdl_clear_event_queue();
    sdl_clear_event_queue();
#endif

    int i;
    for (i = 0; i < NR_CMD; i ++) {
      if (strcmp(cmd, cmd_table[i].name) == 0) {
        if (cmd_table[i].handler(args) < 0) { return; }
        break;
      }
    }

    if (i == NR_CMD) { printf("Unknown command '%s'\n", cmd); }
  }
}

void init_sdb() {
  /* Compile the regular expressions. */
  init_regex();

  /* Initialize the watchpoint pool. */
  init_wp_pool();
}
