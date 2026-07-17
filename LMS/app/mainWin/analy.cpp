#include <graphics.h>		// 引用图形库头文件
#include <conio.h>
#include "../../View/control.h"
#include "../../Public/public.h"
#include "../../Public/file.h"
#include "../data.h"
#include "analy.h"

//订单统计显示
DATA_T *analyshow(LNode *objectList,DateTime datetime,int n,DATA_T *D){
	
	settextcolor(BLACK);
	char text0[100]="===========================订单统计结果==============================";
	char text1[100]="统计时间：         至";
	char text2[100]="按货物类型统计：";
	
	char timestr0[30]={0};
	char timestr1[30]={0};
	char str1[30]={0};
	OBJECT_T *p;
	
	sprintf(timestr1,"%04d-%02d-%02d ",datetime.year,datetime.month,datetime.day);
	if(n==1) {
		sprintf(timestr0,"%04d-%02d-%02d ",datetime.year,datetime.month,datetime.day);
	}
	else if(n==2){
		sprintf(timestr0,"%04d-%02d-%02d ",datetime.year,datetime.month,datetime.day-datetime.week+1);
	}
	else if(n==3){
		sprintf(timestr0,"%04d-%02d-%02d ",datetime.year,datetime.month,1);
	}
	
	int total = getListNodeCount(objectList);
	for(int k=0;k<total;k++){
	        p=(OBJECT_T *)findNode(objectList,k);
	        
	        if(strcmp(p->time,timestr0)>=0 && strcmp(p->time,timestr1)<=0){
	        	D->count++;
	        	if(p->state==4) D->complete++;
				else if(p->state==5) D->falsecount++;
				else if(p->state==3) D->transcount++;
				if(p->type==1) D->commem++;
				else if(p->type==2) D->fragil++;
				else if(p->type==3) D->cold_chain++;
				else if(p->type==4) D->danger++;
	        }
	
			
	}
		
	if(D->count>0){
		D->complete_rate=(double)D->complete/D->count;
		D->fale_rate=(double)D->falsecount/D->count;
		D->rate1=(double)D->commem*100/D->count;
		D->rate2=(double)D->fragil*100/D->count;
		D->rate3=(double)D->cold_chain*100/D->count;
		D->rate4=(double)D->danger*100/D->count;
		
	}	

	outtextxy(60,190,text0);
	
	outtextxy(60,210,text1);
	outtextxy(150,210,timestr0);
	outtextxy(270,210,timestr1);
	outtextxy(60,320,text2);

	char buf[100] = {0};
	sprintf(buf, "总订单数：%d | 完成订单数：%d |  订单完成率：%.2f%%", D->count,D->complete,D->complete_rate);
	outtextxy(60,240,buf);
	
	char buf1[100] = {0};
	sprintf(buf1, "驳回订单数：%d | 驳回率：%.2f%% |  运输中订单数：%d", D->falsecount,D->fale_rate,D->transcount);
	outtextxy(60,270,buf1);
	
	char buf2[100] = {0};
	sprintf(buf2, "普通货物：%d单（%.2f%%）   易碎货物：%d单（%.2f%%）",D->commem ,D->rate1,D->fragil,D->rate2);
	outtextxy(60,350,buf2);
	
	char buf3[100] = {0};
	sprintf(buf3, "冷链货物：%d单（%.2f%%）   危险品：%d单（%.2f%%）",D->cold_chain ,D->rate3,D->danger,D->rate4);
	outtextxy(60,380,buf3);

	return D;
	
} 

 

//14
int analyWin(){
	WINDOW_T analyWin={55,140,700,300,WHITE,5,{
		{60,140,60,40,"今日",LIGHTCYAN,CYAN,WHITE,BUTTON,1},
		{130,140,60,40,"本周",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{200,140,60,40,"本月",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{200,520,100,40,"导出",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{350,520,100,40,"返回",LIGHTCYAN,CYAN,WHITE,BUTTON},
		}};
		
		DateTime datetime;
		datetime=getDateTime();
		static int n=1; 
		DATA_T *p;
		p=(DATA_T *)malloc(sizeof(DATA_T));
		memset(p,0,sizeof(DATA_T));
	
		cleanBk();
		window_show(analyWin); 
		analyshow(objectList,datetime,n,p);
		analyWin=window_run(analyWin);
	
	
		if(analyWin.current==0){
			n=1;
			return 14;
		}else if(analyWin.current==1){
			n=2;
			return 14;
		}
		else if(analyWin.current==2){
			n=3;
			return 14;
		}
		else if(analyWin.current==3){

			//写入文件
			char dayFileName[64];
			if(n==1) {
				sprintf(dayFileName, "data/%04d-%02d-%02d日统计表.txt",datetime.year,datetime.month,datetime.day);
				FILE *fp_day = fopen(dayFileName,"w");
				if(fp_day != NULL){
				    fprintf(fp_day,
					"总订单数：%d | 完成订单数：%d |  订单完成率：%.2f%%\n"
					"驳回订单数：%d | 驳回率：%.2f%% |  运输中订单数：%d\n"
					"普通货物：%d单（%.2f%%）   易碎货物：%d单（%.2f%%）\n"
					"冷链货物：%d单（%.2f%%）   危险品：%d单（%.2f%%）",p->count,p->complete,p->complete_rate,p->falsecount,p->fale_rate,p->transcount
					,p->cold_chain,p->rate3,p->danger,p->rate4,p->commem,p->rate1,p->fragil,p->rate2);
				}
			}
			else if(n==2){
				sprintf(dayFileName, "data/%04d-%02d-%02d周统计表.txt",datetime.year,datetime.month,datetime.day);
				FILE *fp_day = fopen(dayFileName,"w");
				if(fp_day != NULL){
				    fprintf(fp_day,
					"总订单数：%d | 完成订单数：%d |  订单完成率：%.2f%%\n"
					"驳回订单数：%d | 驳回率：%.2f%% |  运输中订单数：%d\n"
					"普通货物：%d单（%.2f%%）   易碎货物：%d单（%.2f%%）\n"
					"冷链货物：%d单（%.2f%%）   危险品：%d单（%.2f%%）",p->count,p->complete,p->complete_rate,p->falsecount,p->fale_rate,p->transcount
					,p->cold_chain,p->rate3,p->danger,p->rate4,p->commem,p->rate1,p->fragil,p->rate2);
				}
			}  
			else if(n==3){
				sprintf(dayFileName, "data/%04d-%02d月统计表.txt",datetime.year,datetime.month);
				FILE *fp_day = fopen(dayFileName,"w");
				if(fp_day != NULL){
				    fprintf(fp_day,
					"总订单数：%d | 完成订单数：%d |  订单完成率：%.2f%%\n"
					"驳回订单数：%d | 驳回率：%.2f%% |  运输中订单数：%d\n"
					"普通货物：%d单（%.2f%%）   易碎货物：%d单（%.2f%%）\n"
					"冷链货物：%d单（%.2f%%）   危险品：%d单（%.2f%%）",p->count,p->complete,p->complete_rate,p->falsecount,p->fale_rate,p->transcount
					,p->cold_chain,p->rate3,p->danger,p->rate4,p->commem,p->rate1,p->fragil,p->rate2);
				}
			} 
			
			CONTROL_T miniWin={245,300,200,80,"导出成功！",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
			control_show(miniWin) ;
			Sleep(1000); 
			return 14; 
		}
		else if(analyWin.current==4){
			return 2;
		}
	
}




