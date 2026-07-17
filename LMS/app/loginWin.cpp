#include <graphics.h>		// 引用图形库头文件
#include <conio.h>
#include "../View/control.h"
#include "data.h"
#include "../Public/list.h"
#include "../Public/public.h"
#include "loginWin.h"


int loginWin(){
		WINDOW_T loginWin={240,240,300,180,WHITE,6,{
		{245,250,80,50,"用户名:",WHITE,WHITE,CYAN,LABEL,0},     //0
		{245,305,80,50,"密码： ",WHITE,WHITE,CYAN,LABEL,0},		//1
		{330,250,200,50,"",CYAN,LIGHTCYAN,WHITE,EDIT,1},		//2
		{330,305,200,50,"",CYAN,LIGHTCYAN,WHITE,EDIT_PWD,0},	//3
		{245,360,130,50,"登录",CYAN,LIGHTCYAN,WHITE,BUTTON,0},	//4
		{400,360,130,50,"返回",CYAN,LIGHTCYAN,WHITE,BUTTON,0},
	}} ; 
	cleanBk();
	window_show(loginWin); 
	loginWin=window_run(loginWin);
	
	if(loginWin.current==4){
		char name[20]={0};
		char pwd[20]={0}; 
		//登录验证
		//获取用户名和密码
		strcpy(name,loginWin.controls[2].text);
		strcpy(pwd,loginWin.controls[3].text);
		
	//	printf("%s,%s",name,pwd);
		//遍历链表
		int i=0;
		int flag=0;
		for(i=0;i<getListNodeCount(userList);i++){
			p1=(USER_T *)findNode(userList,i);
			if(strcmp(name,p1->name)==0 && strcmp(pwd,p1->passwd)==0){
				//弹窗 
				CONTROL_T miniWin={245,300,200,80,"登录成功",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
				control_show(miniWin) ;
				file_pos=i;
				
				//延时
				Sleep(500);
				flag=1;
				if(p1->role==1) return 2; 
				else if(p1->role==2) return  4;
				else if(p1->role==3) return  5;
				else if(p1->role==4) return  3;
			}
		} 
		if (flag==0){
				//弹窗 
				
				CONTROL_T miniWin={245,300,200,80,"登录失败",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
				control_show(miniWin) ;
				
				//延时
				Sleep(1500);
				
		}
		return 1; 
	}else if(loginWin.current==5){
		return 0;
	}

}






