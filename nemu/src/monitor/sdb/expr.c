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

/* We use the POSIX regex functions to process regular expressions.
 * Type 'man regex' for more information about POSIX regex functions.
 */
#include <regex.h>

enum {
  TK_NOTYPE = 256, TK_EQ=255,TK_NEQ=254,
  TK_AND=253,TK_OR=252,TK_NOT=257,TK_XOR=258,//与、或、非、或非操作，暂时用不到

  /* TODO: Add more token types */
  TK_HNUM=251,TK_DNUM=250,//十六进制整数与十进制整数
  TK_NEG=259,TK_ADDR=260//负数与地址（指针）
};
//声明结构体rule，并创建全局结构体数组rules【】
static struct rule {
  const char *regex;
  int token_type;
} rules[] = {

  /* TODO: Add more rules.
   * Pay attention to the precedence level of different rules.
   */
//要用正则表达式识别（即匹配） Log("Exercise: Please remove me in the source code and compile NEMU again.");各个token
  {"\\s+", TK_NOTYPE},    // spaces 分析：+表示匹配前一个字符一次或多次
  {"\\+", '+'},         // plus
  {"==", TK_EQ},        // equal
  {"\\-",'-'},
  {"\\*",'*'},
  {"\\/",'/'},
  {"\\(",'('},
  {"\\)",')'},
  {"[0-9]+",TK_DNUM},
};

#define NR_REGEX ARRLEN(rules)

static regex_t re[NR_REGEX] = {};

/* Rules are used for many times.
 * Therefore we compile them only once before any usage.
 */
void init_regex() {
  int i;
  char error_msg[128];
  int ret;

  for (i = 0; i < NR_REGEX; i ++) {
    ret = regcomp(&re[i], rules[i].regex, REG_EXTENDED);
    if (ret != 0) {
      regerror(ret, &re[i], error_msg, 128);
      panic("regex compilation failed: %s\n%s", error_msg, rules[i].regex);
    }
  }
}
typedef struct token {
  int type;
  char str[32];
} Token;//每个Token结构体，type存放类型（如TK_EQ），str存放值（如整数）

static Token tokens[512] __attribute__((used)) = {};//包含32个Token结构体的结构体数组tokens
static int nr_token __attribute__((used))  = 0;//可用于首尾指示

static bool make_token(char *e) {
  int position = 0;
  int i;
  regmatch_t pmatch;
  nr_token = 0;
  while (e[position] != '\0') {
    /* Try all rules one by one. */
    for (i = 0; i < NR_REGEX; i ++) {
      if (regexec(&re[i], e + position, 1, &pmatch, 0) == 0 && pmatch.rm_so == 0) {
        char *substr_start = e + position;
        int substr_len = pmatch.rm_eo;
        Log("match rules[%d] = \"%s\" at position %d with len %d: %.*s",
            i, rules[i].regex, position, substr_len, substr_len, substr_start);
//substr_start是匹配字段的首地址，substr_len是长度
        position += substr_len;
        /* TODO: Now a new token is recognized with rules[i]. Add codes
         * to record the token in the array `tokens'. For certain types
         * of tokens, some extra actions should be performed.
         */
         
        switch (rules[i].token_type) {
		case (TK_NOTYPE):
			break;
		case '+':
			tokens[nr_token++].type='+';
			
			break;
		case '-':
			if(i==0 || (tokens[nr_token-1].type != TK_DNUM && tokens[nr_token-1].type != ')')){
				tokens[nr_token++].type=TK_NEG;
			}
			else tokens[nr_token++].type='-';
			
			break;
		case '*':
			if(i==0 || (tokens[nr_token-1].type != TK_DNUM && tokens[nr_token-1].type != ')')){
				tokens[nr_token++].type=TK_ADDR;
			}
			else tokens[nr_token++].type='*';

			break;
		case '/':
			tokens[nr_token++].type='/';

			break;
		case TK_EQ:
			tokens[nr_token++].type=rules[i].token_type;

			break;
		case TK_NEQ:
			tokens[nr_token++].type=rules[i].token_type;

			break;
		case '(':
			tokens[nr_token++].type=rules[i].token_type;

			break;
		case ')':
			tokens[nr_token++].type=rules[i].token_type;

			break;
		case (TK_DNUM):
			tokens[nr_token++].type=rules[i].token_type;
			if(substr_len<32){
				strncpy(tokens[nr_token-1].str,substr_start,substr_len);
			}
			else{
				printf("the data is too long,so only write in the former 31 numbers\n");
			}
			break;
		default:
			TODO();
			
        }
	break;
      }
    }

    if (i == NR_REGEX) {
      printf("no match at position %d\n%s\n%*.s^\n", position, e, position, "");
      return false;
    }
  }

  return true;
}
///////////////////////////////////////////////////////最外层括号匹配检查函数
static bool check_parentheses(int p, int q){
  int i,cnt = 0;
  if(tokens[p].type != '(' || tokens[q].type != ')') 
    return false;
  for(i = p; i <= q; i++){
    if(tokens[i].type == '(') 
      cnt++;
    else if(tokens[i].type == ')') 
      cnt--;
    if(cnt == 0 && i<q) 
      return false;
  }
  if(cnt < 0) return false;
  return true;
}
/////////////////////////////////////////////////////////操作优先级判断
int oprator_level(int op_type){
  switch(op_type){
    case '+': return 1;
    case '-': return 1;
    case '*': return 2;
    case '/': return 2;
    case (TK_NEG): return 3;//不加括号会被当成acsii码用
    case (TK_ADDR): return 3;
	case -1: return 999;
    default:  
      printf("Undefine oprator\n");
      assert(0);
  }
}
///////寻找主运算符
int main_op(int p,int q){
	int i=p;
	int mark=p;
	int op_type=-1;//利用acsii码没有负数
	while(i<=q){
		if(tokens[i].type=='('){
			while(tokens[i].type!=')'){
				i++;
			}
			i++;
			if(i>=q) break;
		}
		else if(tokens[i].type==TK_DNUM){
			i++;
			if(i>=q) break;
		}
		if(oprator_level(tokens[i].type)<=oprator_level(op_type)){
			op_type=tokens[i].type;
			mark=i;
		}
		i++;
	}
	return mark;
}
//利用eval函数进行表达式求职
word_t eval(int p,int q){
  if (p > q) {
    /* Bad expression */
    assert(0 && "error expression");
    return 1;
  }
  else if (p == q) {
    /* Single token.
     * For now this token should be a number.
     * Return the value of the number.
     */
	if(tokens[p].type==TK_DNUM){
		return (word_t)atoi(tokens[p].str);
	}
  }
  else if (check_parentheses(p, q) == true) {
    /* The expression is surrounded by a matched pair of parentheses.
     * If that is the case, just throw away the parentheses.p]
     */
    return eval(p + 1, q - 1);
  }
  else {
    int op = main_op(p,q);
    int op_type=tokens[op].type;

    if(op_type==TK_NEG){
    	word_t val3 = eval(op + 1,q);
    	return -val3;
    }
    word_t val1 = eval(p, op - 1);
    word_t val2 = eval(op + 1, q);

    switch (op_type) {
      case '+': return val1 + val2;
      case '-': return val1 - val2; 
      case '*': return val1 * val2;
      case '/': return val1 / val2;
      default: assert(0 && "Error operation type");
    }
  }
  return 0;
}


word_t expr(char *e, bool *success) {
  if (!make_token(e)) {
    *success = false;
    return 0;
  }
  *success=make_token(e);
  assert(*success == true);
  return (word_t)eval(0,nr_token-1);

  /* TODO: Insert codes to evaluate the expression. */
	
  return 0;
}
