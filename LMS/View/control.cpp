#include <graphics.h>		// 引用图形库头文件=
//#include <conio.h>
#include <stdio.h>
#include "control.h"
#include "../Public/public.h"



//控件显示
void control_show(CONTROL_T ctrl){
	int i=0;
	char str[20]={0};
	setbkmode(TRANSPARENT);
	if(ctrl.type==BUTTON || ctrl.type==EDIT || ctrl.type==EDIT_PWD  || ctrl.type==SLECT || ctrl.type==SLECTED){
		if(ctrl.state==1){
			setfillcolor(ctrl.bgColor1);
		}
		else{
			setfillcolor(ctrl.bgColor0);
		}	
		fillrectangle(ctrl.x,ctrl.y,ctrl.x+ctrl.width,ctrl.y+ctrl.height);
	}
	
	//文本
	settextcolor(ctrl.textColor);
	RECT r = {ctrl.x,ctrl.y+15,ctrl.x+ctrl.width,ctrl.y+ctrl.height};//划定文本框的范围 
	if(ctrl.type==LABEL || ctrl.type== EDIT) {
		//outtextxy(ctrl.x+5,ctrl.y+15,ctrl.text);
		
		if(ctrl.height<78){
			drawtext(ctrl.text, &r, DT_LEFT | DT_SINGLELINE);//文本框内靠左输出 
		}else if(ctrl.height>=79){
			drawtext(ctrl.text, &r, DT_LEFT | DT_WORDBREAK);
		}

	}else if(ctrl.type==BUTTON){
		settextstyle(TEXT_HIGH,TEXT_WIDTH,_T("思源黑体"));
		int center=ctrl.x+(ctrl.width-strlen(ctrl.text )*TEXT_WIDTH)/2;
		
		outtextxy(center,ctrl.y+15,ctrl.text);
		
		
	}
	else if(ctrl.type== EDIT_PWD){
		for(i=0;i<strlen(ctrl.text);i++){
			str[i]='*';
		}
	 
		//outtextxy(ctrl.x+5,ctrl.y+15,str);
		
		drawtext(str, &r,  DT_LEFT | DT_SINGLELINE);
	}
	else if(ctrl.type== SLECT || ctrl.type== SLECTED){
		//"请选择数据,管理员,仓储员,调度员,客服"
		char buf[20]={0};
		sscanf(ctrl.text,"%[^,]",buf);//截取text字符串从开头到逗号
		outtextxy(ctrl.x+5,ctrl.y+15,buf);
		outtextxy(ctrl.x+ctrl.width-15,ctrl.y+15,"v");
	}
	
}

//显示表格
void table_show(TABLE_T table,int pageNow,int pageNum){
	int i,j;
	//1画格子
	int w=table.width/table.col;
	int h=table.height/table.row; 
	
	setfillcolor(WHITE);
	setlinecolor(CYAN);
	settextcolor(CYAN);
	
	for(i=0;i<table.row;i++){
		for(j=0;j<table.col;j++){
			//清空面板
			fillrectangle(table.x+w*j,table.y+h*i,table.x+w*j+w,table.y+h*i+h);
			//画空心矩形
			rectangle(table.x+w*j,table.y+h*i,table.x+w*j+w,table.y+h*i+h); 
		}
		
		
	}
	
	//显示首行内容
	for(j=0;j<table.col;j++){
		RECT r = {table.x+w*j,table.y,table.x+w*j+w,table.y+h};
		drawtext(table.text[j], &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	} 
	
	//3.显示表格内容
	for(i=1;i<table.row;i++){
		for(j=0;j<table.col;j++){
			RECT r1 = {table.x+w*j,table.y+h*i+5,table.x+w*j+w,table.y+h*i+h};
			drawtext(table.data[i-1][j], &r1, DT_WORDBREAK|DT_CENTER | DT_VCENTER | DT_SINGLELINE);
		}
	}
	

	//4.显示页底
	char str[50]={0};
	sprintf(str,"<-上页 共%d页 当前第%d页 ->下页",pageNum,pageNow);
	
	RECT r2 = {table.x,table.y+table.height,table.x+table.width,table.y+table.height+h};
	drawtext(str, &r2, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
//	outtextxy(table.x+5, table.y + h*i + 5, str);
	
//	printf("已经画出来了\n");
	
}

//窗口显示 
void window_show(WINDOW_T win ){
	int i=0; 
	
	//1.窗口背景颜色
	setfillcolor(win.bgColor);
	fillrectangle(win.x,win.y,win.x+win.width,win.y+win.height);
	
	//显示控件
	for(i=0;i<win.count;i++){
		control_show(win.controls[i]);
	} 
}
//窗口运行驱动
WINDOW_T window_run(WINDOW_T win){
	int i=0;
	char ch1,ch2;
	ExMessage msg;
	char s[10]={0}; 
	int si=0;
	int len[2]={0};
	//找到第一个可以停留焦点的控件
	while(win.controls[i].type==LABEL){
		i++;
		
		if(i==win.count){
			i=0;
		}
	} 
	while(1){
//		ch1=getch();
		while(peekmessage(&msg)){
			
			if(msg.message==WM_KEYDOWN){
				if(msg.vkcode==VK_RETURN){
					if(win.controls[i].type==BUTTON){
				//改变current
					win.current=i; 
					return win;
				}else if(win.controls[i].type==SLECT || win.controls[i].type==SLECTED){
				    //第一次创建下拉选项窗
				    
					//1.定义一个窗口
					static WINDOW_T selectWin={win.controls[i].x,win.controls[i].y+win.controls[i].height,win.controls[i].width,win.controls[i].height,WHITE};
					
				    if(win.controls[i].type==SLECT){
				    	//2.分割字符串
					    //分割字符串      //"请选择数据,管理员,仓储员,调度员,客服"
						char *buf[10]={0};
						int k=0;
						char *token = strtok(win.controls[i].text, ",");
						while (token != NULL) {
	//					    printf("子串：%s\n", token);  // 输出分割后的子串
						    buf[k++]=token;
						    token = strtok(NULL, ",");  // 后续调用：传入 NULL
						}
						selectWin.count=k-1;//保存下拉选项个数
					    //3.构建下拉框组合
					    for(int j=1;j<=k-1;j++){
						    CONTROL_T tmpCtrl={win.controls[i].x,win.controls[i].y+win.controls[i].height*j,win.controls[i].width,
							win.controls[i].height,"",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
						    strcpy(tmpCtrl.text,buf[j]);
						
						    selectWin.controls[j-1]=tmpCtrl;
	//					    //第一个选项为选中状态，为1
	//					    if(j==1){
	//					        selectWin.controls[j-1].state=1;
	//					    }
						}
						//改变下拉框的类型
						win.controls[i].type=SLECTED;
						
					}
					//win.controls[i].state=0;
				    selectWin.controls[0].state=1;
				    int x=0;
					for(x=1;x<4;x++){
				    	selectWin.controls[x].state=0;
					}
					//4.显示下拉框
				   	window_show(selectWin);
					//5.下拉框驱动
					selectWin=window_run(selectWin);
					//6.选项按下回车后选中，要把选项的值拷贝原来的下拉框文本
					strcpy(win.controls[i].text,selectWin.controls[selectWin.current].text);
					//背景重刷
					cleanBk();
					//界面重刷
					window_show(win);
					
					
					
				}
				}
				else if(msg.vkcode==VK_BACK){
					if(win.controls[i].type==EDIT || win.controls[i].type==EDIT_PWD){
						if(strlen(win.controls[i].text)>0){
							win.controls[i].text[strlen(win.controls[i].text)-1]='\0';
							control_show(win.controls[i]);

				}
				
			}
					
				}
				else if(msg.vkcode==VK_DOWN){
					//把自己的颜色变成未被选中
					win.controls[i].state=0; 
					control_show(win.controls[i]);
					
					//移到下一个控件
					do{
						i++;
						if(i==win.count){
							i=0;
						}
					} while(win.controls[i].type==LABEL);
					
					//把自己变成选中
					win.controls[i].state=1; 
					control_show(win.controls[i]);
					
				}
				else if(msg.vkcode==VK_UP){
					//把自己的颜色变成未被选中
					win.controls[i].state=0; 
					control_show(win.controls[i]);
					
					//移到上一个控件
					do{
						if(i==0){
							i=win.count;
						}
						i--;
						
					} while(win.controls[i].type==LABEL);
					
					//把自己变成选中
					win.controls[i].state=1; 
					control_show(win.controls[i]);
				}
				else if(msg.vkcode==VK_LEFT){
					win.current=-1; 
					return win;
				}
				else if(msg.vkcode==VK_RIGHT){
					win.current=-2; 
					return win;
				}
			}
			else if(msg.message==WM_CHAR){
				if(msg.ch>='0' && msg.ch<='9' || msg.ch>='a' && msg.ch<='z' || msg.ch>='A' && msg.ch<='Z'){
					ch1=msg.ch;
					if(win.controls[i].type==EDIT || win.controls[i].type==EDIT_PWD){
						win.controls[i].text[strlen(win.controls[i].text)] = ch1;
						control_show(win.controls[i]);

					}
				}
				else if(((unsigned char )msg.ch)>=(unsigned char)0XA1 && ((unsigned char )msg.ch)<=(unsigned char)0XFE){
					s[si++]=msg.ch;
					if(si==2){
						win.controls[i].text[strlen(win.controls[i].text)]=s[0];
						win.controls[i].text[strlen(win.controls[i].text)]=s[1];
						si=0;
						memset(s,0,10);
						control_show(win.controls[i]);
					}
				}		
		}
		
			}
		}
	}













