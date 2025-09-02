#ifndef __Watchpoint_H__
#define __Watchpoint_H__

#include <common.h>
word_t expr(char *e, bool *success);
typedef struct watchpoint {
  int NO;
  struct watchpoint *next;

  /* TODO: Add more members if necessary */
  char EXPR[100];
  word_t value;

} WP;
void init_wp_pool();
WP* new_wp();
void free_wp(int d,bool* success);
void display_wp();
WP* watchpoint_test();
#endif
