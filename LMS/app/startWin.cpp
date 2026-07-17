#include <graphics.h>		// 引用图形库头文件
#include <conio.h>
#include "../View/control.h"
#include "../Public/public.h"

int startWin(){
	WINDOW_T startWin={290,240,220,180,WHITE,3,{
		{300,250,200,50,"1.登录",CYAN,LIGHTCYAN,WHITE,BUTTON,1},
		{300,305,200,50,"2.忘记密码",CYAN,LIGHTCYAN,WHITE,BUTTON,0},
		{300,365,200,50,"3.退出",CYAN,LIGHTCYAN,WHITE,BUTTON,0},
	}};
	char text1[100]="←→翻页   ↑↓ 选择  enter键 确认";
	
	cleanBk();
	window_show(startWin); 
	settextcolor(BLACK);
	outtextxy(250,500,text1);
	startWin=window_run(startWin);


	if(startWin.current==0){
		return 1;
	}else if(startWin.current==1){
		CONTROL_T miniWin={245,300,200,80,"请联系管理员重置密码",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
		control_show(miniWin) ;
		Sleep(1500); 
		return 0; 
	}
	else if(startWin.current==2){
		exit(0);
	}
}



