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

#include "sdb.h"
#include <isa.h>
#include "watchpoint.h"

#define NR_WP 32
static WP wp_pool[NR_WP] = {};//监视点池
static WP *head = NULL, *free_ = NULL;//head指示启用的watchpoint，free_指示空闲的watchpoint
void init_wp_pool() {
  int i;
  for (i = 0; i < NR_WP; i ++) {
    wp_pool[i].NO = i;
    wp_pool[i].next = (i == NR_WP - 1 ? NULL : &wp_pool[i + 1]);
  }

  head = NULL;
  free_ = wp_pool;//初始化后，free_指向pool的首链表，即wp_pool[0];
}

/* TODO: Implement the functionality of watchpoint */
WP* new_wp()
{
	WP* cur=NULL;
	if(head== NULL)
	{
		cur=free_;
		free_=free_->next;
		head=cur;
		head->next=NULL;
		return head;
	}
	else
	{
		for(cur=head;cur->next != NULL;cur=cur->next){
		}//让cur指向head链表末节点
		assert(free_ != NULL && "There are no available WPs !");
		cur->next = free_;
		free_ = free_->next;
		cur->next->next = NULL;// BIG BUG!!!
		return cur->next;
		
	}
}
void display_wp()//打印所有监视点信息
{
	WP* cur = NULL;
	for(cur=head;cur!=NULL;cur=cur->next)
	{
		printf("NO:%d\tEXPR:%s\tvalue:%ld\n",cur->NO,cur->EXPR,(unsigned long)cur->value);
	}
}
WP* watchpoint_test()//遍历监视点，并在Value有变化时停止，并返回该监视点的指针
{
	WP* cur = NULL;
	if(head==NULL) return NULL;
	for(cur=head;cur!=NULL;cur=cur->next)
	{
		bool success = false;
		word_t Value = expr(cur->EXPR,&success);
		assert(success == true && "Error in wp_test");
		if(Value != cur->value)
		{
			return cur;
		}
	}
	return NULL;
}
//释放指定监视点
void free_wp(int d, bool* success)
{
	WP* cur=head;//忽略了第一个就是要删除的对象的情况,所以删除首wp是出现了段错误
	assert(head!=NULL && "There is no watchpoint to delete!");
	WP* mark=NULL;
	if(free_ != NULL)
	{
		for(mark=free_;mark->next!=NULL;mark=mark->next)
		{
		}//得到指向free_链表尾部（包含free_只有一个node的情况，但后续要考虑free_为空链表的情况）
	}
	if(head->NO==d)
	{
		if(cur->next ==NULL)//head has only ONE node
		{
			mark->next = cur;
			head = NULL;//不删除原有监视点的值，只是将其返还free_，毕竟后续调用时会重新赋值
		}
		else
		{
			if(mark==NULL)//free_ is empty
			{
				free_ = cur;
				head = cur->next;
				free_->next = NULL;
				mark=free_;
			}
			else//free_ is not empty
			{
				mark->next = cur;
				head = head->next;
				cur->next = NULL;
				cur = head;
				mark = mark->next;//保证Mark指向free_尾节点
			}
		}
	}//首节点是待删除节点的情况解决完毕
	else//首节点不是待删除节点
	{
		while(cur->next->NO!=d)
		{
			cur = cur->next;
			assert(cur != NULL && "There is no wp fits your requirement!");
		}//让cur指向待删除节点的上一个节点
		
		if(mark==NULL)
		{
			free_ = cur->next;
			cur->next = cur->next->next;
			free_->next = NULL;
			mark = free_;
		}
		else
		{
			mark->next = cur->next;
			cur->next = cur->next->next;
			mark->next->next = NULL;
			mark = mark->next;
		}
	}
	*success = (mark->NO == d);
}


