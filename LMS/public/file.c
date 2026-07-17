#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include "file.h"
#include "list.h"
/*
函数名：file_open
函数功能：打开文件，文件不存在则新建，否则打开
参数：fileName-文件名 
返回值： 文件指针 
*/ 
FILE *file_open(const char *fileName){
	FILE *fp;
	 
	fp=fopen(fileName,"rb+");
	if(fp==NULL){
		perror("文件打开失败");
		fp=fopen(fileName,"wb+") ;
	} 
	return fp;
}


/*
函数名：file_getSize
函数功能：获得文件大小 
参数：fp-文件名 
返回值： 文件大小 
*/ 
int file_getSize(FILE *fp){
//	FILE *fp;
//	fp=fopen(fileName,"rb+"); 
//	if(fp==NULL){
//		perror("文件打开失败");
//		return -1 ;
//	}
	fseek(fp,0,SEEK_END);
	return ftell(fp);
} 

/*
函数名：file_write
函数功能：读文件写入相应的数组中 
参数：fp:文件指针
	  size：每次读取大小
	  head:结构体数组首地址
	  count: 
返回值：返回文件指针 
*/
void file_write(FILE *fp,int size,void *head,int count){
	int i=0;
	void *p=head;
	rewind(fp);
	for(i=0;i<count;i++){
		fwrite(p,size,1,fp);
		fflush(fp);
		p=p+size;
	}
}


/*
函数名：file_read
函数功能：读文件写入相应的数组中 
参数：fp:文件指针
	  size：每次读取大小
	  head:结构体数组首地址
	  count: 
返回值：返回文件指针 
*/

void file_read(FILE *fp,int size,void *head){
	void *data;
    rewind(fp);
    while (1)
    {
        data = malloc(size);
        memset(data, 0, size);
        // 读取失败/读完直接释放本次内存并退出
        if (fread(data, size, 1, fp) != 1)
        {
            free(data);
            break;
        }
        insertAtTail((LNode*)head, data);
    }
	
}


///*
//函数名：user_file_read
//函数功能：读文件写入相应的数组中 
//参数：fp:文件指针
//	  size：每次读取大小
//	  head:结构体数组首地址
//	  count: 
//返回值：返回文件指针 
//*/
//
//int List_file_read(FILE *fp,void *listHead,int size){
//	void * temp;
//	int i=0 ;
//	rewind(fp);
//	
//	temp=malloc(size);
//	memset(temp,0,size);
//	while(fread(temp,size,1,fp)>0){
//		//InsertDynamicList((List*)listHead ,i,temp,size);
//		i++;
////		p=p+size;
////		count++;
//	
//	}
//	free(temp);
//	return 1;
//}


/*
函数名：file_add
函数功能：在文件尾追加数据 
参数：fp:文件指针
	  size：每次读取大小
	  head:结构体数组首地址
	  count: 
返回值：返回文件指针 
*/
void file_add(FILE *fp,int size,void *data) {
	fseek(fp,0,SEEK_END);
	fwrite(data,size,1,fp);
	fflush(fp);
}


/*
函数名：file_update
函数功能：定位到文件指定位置跟新文件 
参数：fp:文件指针
	  size：数据大小 
	  data:数据地址 
	  index:文件偏移位置 
返回值：返回文件指针 
*/
FILE * file_update(FILE *fp,int size,void *data,int index){
	if (fseek(fp, index, SEEK_SET) != 0) {
        perror("文件指针定位失败");
        return NULL;
    }
    fwrite(data, size,1, fp);
	fflush(fp);
	return fp;
} 

/*函数名:file_read_list
 *函数功能: 读文件存储链表
 *参数: fp: 文件指针
 *      size: 每次读取大小
 *      head: 链表头结点
 * 返回值: 无
 */
void file_read_list(FILE *fp, int size, LNode *head) {
	void *data;
	
	rewind(fp);
	data=malloc(size);
	memset(data,0,size);
	while(fread(data,size,1,fp)>0){
		insertAtTail(head,data);
		data=malloc(size);
		memset(data,0,size);
		
	}
	free(data);
}


/*函数名:list_write_file
 *函数功能: 把链表数据写入文件
 *参数: fp: 文件指针
 *      size: 每次写入大小
 *      head: 链表头结点
 * 返回值: 无
 */
void list_write_file(FILE *fp, int size, LNode *head) {
	
	LNode *p=head;
	
	rewind(fp);
	while(p->next!=NULL){
		p=p->next;
		fwrite(p->data,size,1,fp);
		fflush(fp);
	}
}



















