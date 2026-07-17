#ifndef _PUBLIC_H_
#define _PUBLIC_H_
#include "../app/data.h"
#include <time.h>
typedef struct {
	int year;
	int month;
	int day;
	int hour;
	int minute;
	int second;
	int week;
}DateTime;

/*
函数名：getDateTime
函数功能：获取系统时间
函数参数：无 
返回值： DateTime 结构体 
*/

DateTime getDateTime(); 


//画时间 
void drawTime(); 

//新页面加载
void cleanBk();

//用户名显示
void show_userName(USER_T *p);


#endif



