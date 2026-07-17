#include <graphics.h>		// 引用图形库头文件
#include <conio.h>
#include "../View/control.h"
#include "data.h"
#include "../Public/list.h"
#include "../public/file.h"
#include "chgePwd.h"
#include "../Public/public.h"



int chgePwdwin(){
	WINDOW_T chgePwd={240,240,300,180,WHITE,6,{
		{245,250,80,50,"输入密码:",WHITE,WHITE,CYAN,LABEL,0},
		{245,305,80,50,"确认密码： ",WHITE,WHITE,CYAN,LABEL,0},
		{330,250,200,50,"",CYAN,LIGHTCYAN,WHITE,EDIT_PWD,1},
		{330,305,200,50,"",CYAN,LIGHTCYAN,WHITE,EDIT_PWD,0},
		{245,360,130,50,"确认",CYAN,LIGHTCYAN,WHITE,BUTTON,0},
		{400,360,130,50,"取消",CYAN,LIGHTCYAN,WHITE,BUTTON,0},
	}};
	
	cleanBk();
	
	window_show(chgePwd); 
	chgePwd=window_run(chgePwd);

	//确认按钮 
	if(chgePwd.current==4){
		char pwd0[20]={0};
		char pwd1[20]={0}; 
		
		//获取密码
		strcpy(pwd0,chgePwd.controls[2].text);
		strcpy(pwd1,chgePwd.controls[3].text);
		
		//密码比对 
		if(strcmp(pwd0,pwd1)==0){
			//修改文件
			//先打开文件
			//user_fp=file_open("data/user.txt"); 
			//读取文件初始化链表
			//userList=user_data_init(user_fp);
			
			//USER_T *p=(USER_T *)findNode(userList,0);
			
			
			strcpy(p1->passwd,pwd0);
			
			file_update(user_fp,sizeof(USER_T),p1,file_pos*sizeof(USER_T));
			fflush(user_fp);
			//fclose(user_fp);
			
			//弹窗 
			CONTROL_T miniWin={245,300,200,80,"修改成功",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
			control_show(miniWin) ;
			Sleep(1000); 
			return 0; 
		}else{
			//弹窗 
			CONTROL_T miniWin={245,300,200,80,"密码不一致",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
			control_show(miniWin) ;
			Sleep(1000); 
			return 3; 
		}
	}
	
	if(chgePwd.current==5){
		return 2;
	}
}




