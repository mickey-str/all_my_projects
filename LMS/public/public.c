#include <stdio.h>
#include <time.h>
#include "public.h"
#include <graphics.h>		// 引用图形库头文件
#include <conio.h>
#include <stdio.h>


/*
函数名：getDateTime
函数功能：获取系统时间
函数参数：无 
返回值： DateTime 结构体 
*/

DateTime getDateTime(){
	DateTime datetime={0};
	time_t rowtime=time(NULL);//获取系统时间戳，距离1970年1月1日
	struct tm* local_time=localtime(&rowtime);
	
	datetime.year=local_time->tm_year+1900;
	datetime.month=local_time->tm_mon+1;
	datetime.day=local_time->tm_mday;
	datetime.hour=local_time->tm_hour;
	datetime.minute=local_time->tm_min;
	datetime.second=local_time->tm_sec;
	datetime.week=local_time->tm_wday;
	return datetime;
}


//画时间 
void drawTime(){
	setbkmode(TRANSPARENT);
	DateTime datetime;
	datetime=getDateTime();
	char timeStr[30]={0};
	sprintf(timeStr,"%d-%d-%d  %d:%02d:%02d",datetime.year,datetime.month,datetime.day,datetime.hour,datetime.minute,datetime.second);
	outtextxy(560,100,timeStr);
}

//新页面加载
void cleanBk(){
	IMAGE img;
	loadimage(&img,"img/bk002.png",800,600);	
	putimage(0,0, &img);
	drawTime();
} 

//用户名显示
void show_userName(USER_T *p){
	
	settextcolor(BLACK);
	
	char userStr[30]={0};
	//1-管理员2-仓储员3-调度员4-客服
	if(p->role==1) sprintf(userStr,"当前用户:%s(%s)",p->name,"管理员");
	else if(p->role==2) sprintf(userStr,"当前用户:%s(%s)",p->name,"仓储员");
	else if(p->role==3) sprintf(userStr,"当前用户:%s(%s)",p->name,"调度员");
	else if(p->role==4) sprintf(userStr,"当前用户:%s(%s)",p->name,"客服");
	
	outtextxy(60,100,userStr);
	
} 













