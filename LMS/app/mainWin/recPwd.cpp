#include <graphics.h>		// 引用图形库头文件
#include <conio.h>
#include "../../View/control.h"
#include "../data.h"
#include "../../Public/list.h"
#include "../../public/file.h"
#include "recPwd.h"



int recPwdwin(){
	
	WINDOW_T recPwdwin={240,240,300,180,WHITE,4,{
		{245,250,80,50,"用户名:",WHITE,WHITE,CYAN,LABEL,0},     
		{330,250,200,50,"",CYAN,LIGHTCYAN,WHITE,EDIT,1},		
		{245,360,130,50,"重置",CYAN,LIGHTCYAN,WHITE,BUTTON,0},	
		{400,360,130,50,"返回",CYAN,LIGHTCYAN,WHITE,BUTTON,0},
	}} ;
	
	IMAGE img;
	loadimage(&img,"img/bk002.png",800,600);	
	putimage(0,0, &img);
	
	window_show(recPwdwin); 
	recPwdwin=window_run(recPwdwin);

	//重置按钮 
	if(recPwdwin.current==2){
		char name[20]={0};		
		//获取用户名 
		strcpy(name,recPwdwin.controls[2].text);

		
		//用户名 比对 
		
		int i=0;
		int flag=0;
		for(i=0;i<getListNodeCount(userList);i++){
			USER_T *p=(USER_T *)findNode(userList,i);
			if(strcmp(name,p->name)==0){
				//重置 
				strcpy(p->passwd,"888888");
				file_update(user_fp,sizeof(USER_T),p,i*sizeof(USER_T));
				fflush(user_fp);
				
				
				//弹窗 
				CONTROL_T miniWin={245,300,200,80,"重置成功",CYAN,LIGHTCYAN,WHITE,LABEL,0};
				control_show(miniWin) ;
				
				//延时
				Sleep(1000);
				flag=1;
				return 0 ; 
			}
			
		} 
		if(flag=0){
				//弹窗 
				CONTROL_T miniWin={245,300,200,80,"用户不存在",CYAN,LIGHTCYAN,WHITE,LABEL,0};
				control_show(miniWin) ;
				
				//延时
				Sleep(1000);
			} 
		return 0; 
		
	}
	
	if(recPwdwin.current==3){
		return 0;
	}
	
	
	
	
	
	
}
