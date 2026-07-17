#ifndef _LIST_H_
#define _LIST_H_


typedef struct node{
	void *data;
	struct node *next;
}LNode;


LNode* initList(); // 初始化链表（创建带有头结点的空链表）
LNode* createNode(void * data); // 创建新节点
void insertAtTail(LNode* head, void * data); // 在链表尾部插入节点
// 在指定位置插入节点（位置从0开始，不包括头结点）
int insertAtPosition(LNode* head, void * data, int position);
void deleteNode(LNode* head, int position); // 删除指定位置的节点
// 查找指定值的节点，返回其位置（从0开始，不包括头结点）
void* findNode(LNode* head, int position);
void freeList(LNode* head); // 释放链表内存（包括头结点）
int getListNodeCount(LNode* head);//获取链表结点个数
//打印链表信息
void printList(LNode *head,void (*fun)(void *)); 

// 只清空链表节点，不释放 data（tempList 与 userList 共享 USER_T 指针）
void clearListKeepData(LNode *head);

#endif
