#ifndef _DATA_H_
#define _DATA_H_
#include <stdio.h>
#include "../public/list.h"
extern int file_pos;


typedef struct user_t{
	char ID[6];//
	char name[10];//
	char passwd[10];
	int  role;//1-管理员2-仓储员3-调度员4-客服 
	int state;//1-可用2-不可用 
}USER_T;

//定义用户链表
extern LNode *userList;
extern FILE * user_fp;
extern USER_T *p1;

//初始化用户数据
LNode * user_data_init(FILE * user_fp);

//初始化用户数据


//初始化用户数据

typedef struct object_t{
	char ID[20];// 订单号 
	char name[10];// 
	char tele[12];
	char address[50];        //客户地址 
	char object[20];			//货物名称 
	char place_of_dispatch[50];  //发货地 
	char delivery_address[50];  //收货地 
	int type;                   //1-普通2-易碎3-冷链4-危险品
	double weight;
	int num;
	double vol;
	int state;//1-待审核2-待出库3-运输中4-已送达 5-已驳回 6-待运输 
	char reject_reason[100];
	char pos[10];
	char time[20];
	char timeout[20];
	char resperson[20];
	
	char dispatchID[20]; //调度单号 
    char vehicle[20];    //运输车辆 
    char driver[20];	//司机 
    char route[50];     //路线信息 
    char plan_depart[20];//预计出发时间 
    char plan_arrive[20];//预计到达时间 
    int transport_state; // 0=未调度 1=已出发 2=已到达中转站 3=已送达 4=异常
    char exception_reason[100];//异常原因 
}OBJECT_T;

//统计数据
typedef struct analy_t{
	int count;
	int complete;
	int falsecount;
	int transcount;
	int commem;
	int fragil;
	int cold_chain;
	int danger;
	double complete_rate;
	double fale_rate;
	double rate1;
	double rate2;
	double rate3;
	double rate4;
}DATA_T; 

typedef struct cus_t{
	char time[20];//
	char name[10];//
	char tele[12];
	char question[200];
	char answer[200];
	int state;//1等待处理2正在处理3已处理 
}CUS_T;

//定义货物链表
extern LNode *objectList;
extern FILE * object_fp;

//定义咨询链表
extern LNode *serviceList;
extern FILE * service_fp;

extern LNode *orderreposeList;
extern FILE *orderrepose_fp;


LNode * object_data_init(FILE * object_fp,LNode *objectList1); 
#endif
