#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data.h"
#include "../public/file.h"
#include "../public/list.h"

//用户数据初始化
LNode * user_data_init(FILE * user_fp){
	//1.创建链表
	userList=initList();
	//2.判断文件大小
	if(file_getSize(user_fp)==0){
		//3. 大小为0，初始化用户节点，添加链表，写入文件
		USER_T *p;
		p=(USER_T *)malloc(sizeof(USER_T));
		memset(p,0,sizeof(USER_T));
		
		//ID自动转为1001+count 
		sprintf(p->ID,"%d",1001+getListNodeCount(userList));
		strcpy(p->name,"admin");
		strcpy(p->passwd,"123456");
		p->role=1;
		p->state=1;
		
		
		insertAtTail(userList,p);//添加节点
		//写入文件
		list_write_file(user_fp,sizeof(USER_T),userList);
	}else{
		//4.文件不为0，读取文件数据加入链表
		file_read(user_fp,sizeof(USER_T),userList);
		
	}

	//5.返回链表头结点 
	return userList;
} 

//货物数据初始化
LNode * object_data_init(FILE * object_fp,LNode *objectList1){
	//1.创建链表
	objectList1=initList();
	//2.判断文件大小
	if(file_getSize(object_fp)!=0){
//		//3. 大小为0，初始化货物节点，添加链表，写入文件
//		OBJECT_T *p;
//		p=(OBJECT_T *)malloc(sizeof(OBJECT_T));
//		memset(p,0,sizeof(OBJECT_T));
//		
//		insertAtTail(objectList,p);//添加节点
//		//写入文件
//		list_write_file(object_fp,sizeof(OBJECT_T),objectList);
		//4.文件不为0，读取文件数据加入链表
		file_read(object_fp,sizeof(OBJECT_T),objectList1);
	}
//	else{
//		//4.文件不为0，读取文件数据加入链表
//		file_read(object_fp,sizeof(OBJECT_T),objectList);
//		
//	}

	//5.返回链表头结点 
	return objectList1;
} 


