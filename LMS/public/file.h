#ifndef _FILE_H_
#define _FILE_H_
#include "list.h"
/*
函数名：file_open
函数功能：打开文件，文件不存在则新建，否则打开
参数：fileName-文件名 
返回值： 文件指针 
*/ 
FILE *file_open(const char *fileName);

/*
函数名：file_getSize
函数功能：获得文件大小 
参数：fileName-文件名 
返回值： 文件大小 
*/ 
int file_getSize(FILE *fp);

/*
函数名：file_write
函数功能：读文件写入相应的数组中 
参数：fp:文件指针
	  size：每次读取大小
	  head:结构体数组首地址
	  count: 
返回值：返回文件指针 
*/
void file_write(FILE *fp,int size,void *head,int count);


//读用户文件数据添加到动态顺序表 
void file_read(FILE *fp,int size,void *head);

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
//int List_file_read(FILE *fp,void *listHead,int size);

/*
函数名：file_add
函数功能：在文件尾追加数据 
参数：fp:文件指针
	  size：每次读取大小
	  head:结构体数组首地址
	  count: 
返回值：返回文件指针 
*/
void file_add(FILE *fp,int size,void *data) ;

/*
函数名：file_update
函数功能：定位到文件指定位置跟新文件 
参数：fp:文件指针
	  size：数据大小 
	  data:数据地址 
	  index:文件偏移位置 
返回值：返回文件指针 
*/
FILE * file_update(FILE *fp,int size,void *data,int index);

/*函数名:file_read_list
 *函数功能: 读文件存储链表
 *参数: fp: 文件指针
 *      size: 每次读取大小
 *      head: 链表头结点
 * 返回值: 无
 */
void file_read_list(FILE *fp, int size, LNode *head);

/*函数名:list_write_file
 *函数功能: 把链表数据写入文件
 *参数: fp: 文件指针
 *      size: 每次写入大小
 *      head: 链表头结点
 * 返回值: 无
 */
void list_write_file(FILE *fp, int size, LNode *head);

#endif
