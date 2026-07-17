#include <stdio.h>
#include <stdlib.h>
#include "list.h"

// 初始化链表（创建带有头结点的空链表）
LNode* initList(){
	LNode* head;
	
	head=(LNode*)malloc(sizeof(LNode));
	if(head==NULL){
		printf("内存分配失败");
		exit(1); 
	}
	head->data=NULL;
	head->next=NULL;
	return head;
} 

// 创建新节点
LNode* createNode(void * data){
	LNode* newLNode;
	
	newLNode=(LNode*)malloc(sizeof(LNode));
	if(newLNode==NULL){
		printf("内存分配失败");
		exit(1); 
	}
	newLNode->data=data;
	newLNode->next=NULL;
	return newLNode;
}

// 在链表尾部插入节点
void insertAtTail(LNode* head, void * data){
	LNode *p=head;
	LNode* newLNode=createNode(data);
	
	while(p->next!=NULL){
		p=p->next;
	}
	
	p->next=newLNode;
}

// 在指定位置插入节点（位置从0开始，不包括头结点）
int insertAtPosition(LNode* head, void * data, int position){
	LNode *p=head;
	LNode* newLNode;
	int i=0;
	
	if(position<0){
		printf("位置不合法"); 
		return 0;
	}
	
	while(p->next!=NULL&&i<position){
		p=p->next;
		i++;
	}
	if(i==position){
		newLNode=createNode(data);
		newLNode->next=p->next;
		p->next=newLNode;
	
	}
	return 0;
}

// 删除指定位置的节点
void deleteNode(LNode* head, int position){
	LNode* p=head;
	LNode* q=p->next;
	
	int i=0;
	
	if(position<0){
		printf("位置不合法");
		return;
	}
	while(q!=NULL&&i<position){
		p=p->next;
		q=p->next;
		i++;
	}
	
	if(i==position){
		
		p->next=q->next;
		free(q->data);
		free(q);
	}
}

// 查找指定值的节点，返回其位置（从0开始，不包括头结点）
void* findNode(LNode* head, int position){
	LNode* p=head->next;
	int i=0;
	
	while(p!=NULL){
		if(i==position){
			return p->data;
		}
		p=p->next;
		i++;
	}
	return NULL;
}

 // 释放链表内存（包括头结点）
void freeList(LNode* head){
	LNode* temp;
	
	while(head!=NULL){
		temp=head;
		head=head->next;
		if(temp->data!=NULL){
			free(temp->data);
		}
		free(temp);
	}
}

//获取链表结点个数
int getListNodeCount(LNode* head){
	LNode* p=head->next;
	int count =0;
	
	while(p!=NULL){
		count++;
		p=p->next;
		
	}
	return count;
}

//打印链表信息
void printList(LNode *head,void (*fun)(void *)){
	LNode* p=head->next;
	
	while(p!=NULL){
		fun(p->data);
		p=p->next;
	}
}

// 只清空链表节点，不释放 data（tempList 与 userList 共享 USER_T 指针）
void clearListKeepData(LNode *head){
	LNode *p = head;
	while(p->next != NULL){
		LNode *q = p->next;
		p->next = q->next;
		free(q);
	}
}

