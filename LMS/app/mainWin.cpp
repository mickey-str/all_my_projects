#include <graphics.h>		// 引用图形库头文件
#include <conio.h>
#include "../View/control.h"
#include "mainWin.h"
#include "../Public/public.h"



int mainWin(){
		WINDOW_T Win={290,155,220,330,WHITE,8,{
		{300,160,200,40,"1、系统管理",LIGHTCYAN,CYAN,WHITE,BUTTON,1},
		{300,200,200,40,"2、订单管理",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,240,200,40,"3、仓储管理",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,280,200,40,"4、运输管理",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,320,200,40,"5、统计分析",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,360,200,40,"6、客户服务",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,400,200,40,"7、密码修改",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,440,200,40,"8、退出系统",LIGHTCYAN,CYAN,WHITE,BUTTON},
		}};
	
		cleanBk();

		
	
		show_userName(p1);
		window_show(Win); 
		Win=window_run(Win);
	
	
		if(Win.current==0){
			return 10;
		}else if(Win.current==1){
			return 11;
		}
		else if(Win.current==2){
			return 12;
		}
		else if(Win.current==3){
			return 13;
		}
		else if(Win.current==4){
			return 14;
		}
		else if(Win.current==5){
			return 15;
		}else if(Win.current==6){
			return 16; 
		}else if(Win.current==7){
			return 0;
		}
}

int mainWin_2(){
	WINDOW_T storeManageWin={290,195,220,180,WHITE,4,{
		{300,200,200,40,"1、货物入库",LIGHTCYAN,CYAN,WHITE,BUTTON,1},
		{300,240,200,40,"2、货物出库",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,280,200,40,"3、库存管理",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,320,200,40,"4、退出",LIGHTCYAN,CYAN,WHITE,BUTTON},
		}};
		
	
		cleanBk();
		show_userName(p1);
		window_show(storeManageWin); 
		storeManageWin=window_run(storeManageWin);
	
	
		if(storeManageWin.current==0){
			return 210;
		}else if(storeManageWin.current==1){
			return 211;
		}
		else if(storeManageWin.current==2){
			return 212;
		}
		else if(storeManageWin.current==3){
		
			return 0;
		}
	
}


int mainWin_3(){
	WINDOW_T tansmitManageWin={290,195,220,180,WHITE,4,{
		{300,200,200,40,"1、运输调度和跟踪",LIGHTCYAN,CYAN,WHITE,BUTTON,1},
		{300,240,200,40,"2、车辆管理",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,280,200,40,"3、司机管理",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,320,200,40,"4、退出",LIGHTCYAN,CYAN,WHITE,BUTTON},
		}};
		
	
		cleanBk();
		show_userName(p1);
		window_show(tansmitManageWin); 
		tansmitManageWin=window_run(tansmitManageWin);
	
	
		if(tansmitManageWin.current==0){
			return 310;
		}else if(tansmitManageWin.current==1){
			CONTROL_T mini={245,300,200,80,"选做，空",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(mini);
            Sleep(1000);
            return 5;
		}
		else if(tansmitManageWin.current==2){
			CONTROL_T mini={245,300,200,80,"选做，空",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(mini);
            Sleep(1000);
            return 5;
		}
		else if(tansmitManageWin.current==3){
		
			return 0;
		}
}


int mainWin_4(){
	WINDOW_T Win_4={290,195,220,280,WHITE,7,{
		{300,200,200,40,"1、创建订单",LIGHTCYAN,CYAN,WHITE,BUTTON,1},
		{300,240,200,40,"2、订单审核",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,280,200,40,"3、订单查询",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,320,200,40,"4、订单修改",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,360,200,40,"5、订单跟踪",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,400,200,40,"6、客户服务",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,440,200,40,"7、退出",LIGHTCYAN,CYAN,WHITE,BUTTON},
		}};
		
	
		cleanBk();
		show_userName(p1);
		window_show(Win_4); 
		Win_4=window_run(Win_4);
	
	
		if(Win_4.current==0){
			return 110;
		}else if(Win_4.current==1){
			return 112; 
		}
		else if(Win_4.current==2){
			return 111;
		}
		else if(Win_4.current==3){
			return 113;
		}
		else if(Win_4.current==4){
			return 114;
		}
		else if(Win_4.current==5){
			return 15;
		}
		else if(Win_4.current==6){
			return 0;
		}
	
}



