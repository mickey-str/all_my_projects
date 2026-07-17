#include <graphics.h>		// 引用图形库头文件
#include <conio.h>
#include "../../View/control.h"
#include "../../Public/public.h"
#include "../../Public/file.h"
#include "../data.h"
#include "sysManage.h"


//10
int system_manage_Win(){
	WINDOW_T system_manage_Win={290,155,220,330,WHITE,8,{
		{300,160,200,40,"1、创建用户",LIGHTCYAN,CYAN,WHITE,BUTTON,1},
		{300,200,200,40,"2、用户查询",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,240,200,40,"3、密码重置",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,280,200,40,"4、角色管理",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,320,200,40,"5、仓库配置",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,360,200,40,"6、运输路线配置",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,400,200,40,"7、数据备份",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,440,200,40,"8、返回上级",LIGHTCYAN,CYAN,WHITE,BUTTON},
		}};
		
	
		cleanBk();
		show_userName(p1);
		window_show(system_manage_Win); 
		system_manage_Win=window_run(system_manage_Win);
	
	
		if(system_manage_Win.current==0){
			return 100;
		}else if(system_manage_Win.current==1){
			return 101;
		}
		else if(system_manage_Win.current==2){
			return 102;
		}
		else if(system_manage_Win.current==3){
			
		}
		else if(system_manage_Win.current==4){
			
		}
		else if(system_manage_Win.current==5){
			
		}else if(system_manage_Win.current==6){
			 
		}else if(system_manage_Win.current==7){
			return 2;
		}
	
}




//创建用户界面 
int addUserWin(){
	WINDOW_T addUserWin={240,240,290,230,WHITE,8,{
	    {245,250,80,50,"用户名：",WHITE,WHITE,CYAN,LABEL,0}, //0
	    {245,305,80,50,"密  码：",WHITE,WHITE,CYAN,LABEL,0}, //1
	    {245,360,80,50,"角  色：",WHITE,WHITE,CYAN,LABEL,0}, //2
	    {320,250,200,50,"",CYAN,LIGHTCYAN,WHITE,EDIT,1}, //3
	    {320,305,200,50,"",CYAN,LIGHTCYAN,WHITE,EDIT_PWD,0}, //4
	    {320,360,200,50,"请选择数据,管理员,仓储员,调度员,客服",CYAN,LIGHTCYAN,WHITE,SLECT,0},//5 
	    {245,415,130,50,"创建",CYAN,LIGHTCYAN,WHITE,BUTTON,0}, //6
	    {390,415,130,50,"返回",CYAN,LIGHTCYAN,WHITE,BUTTON,0}, //7
}};
	cleanBk();
	
	window_show(addUserWin); 
	addUserWin=window_run(addUserWin);

	if(addUserWin.current==6 ){
		
		if(addUserWin.controls[3].text!=NULL && addUserWin.controls[4].text!=NULL && strlen(addUserWin.controls[5].text)<7 
		&& strlen(addUserWin.controls[3].text)<10 && strlen(addUserWin.controls[3].text)>0 && strlen(addUserWin.controls[4].text)<10 
		&& strlen(addUserWin.controls[4].text)>0){
			USER_T *p;
			p=(USER_T *)malloc(sizeof(USER_T));
			memset(p,0,sizeof(USER_T));
			strcpy(p->name,addUserWin.controls[3].text);
			
			//用户名不得重复 
			int i=0;
			int flag=0;
			for(i=0;i<getListNodeCount(userList);i++){
				USER_T *p0=(USER_T *)findNode(userList,i);
				if(strcmp(p->name,p0->name)==0){
					//弹窗 
					//settextcolor(BLACK);
					CONTROL_T miniWin={245,300,200,80,"用户名重复！",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
					control_show(miniWin) ;
					
					//延时
					Sleep(1000);
					return 100;
				}
				
			} 
			if(flag==0){
					//ID自动转为1001+count 
					sprintf(p->ID,"%d",1001+getListNodeCount(userList));
					
					strcpy(p->passwd,addUserWin.controls[4].text);
					p->state=1;
					
					if(strcmp(addUserWin.controls[5].text,"管理员")==0) p->role=1;
					else if (strcmp(addUserWin.controls[5].text,"仓储员")==0)  p->role=2;
					else if (strcmp(addUserWin.controls[5].text,"调度员")==0)  p->role=3;
					else if (strcmp(addUserWin.controls[5].text,"客服")==0)  p->role=4;
			
					insertAtTail(userList,p);//添加节点
					//写入文件
					file_add(user_fp,sizeof(USER_T),p) ;
					
					//弹窗 
					CONTROL_T miniWin={245,300,200,80,"创建成功",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
					control_show(miniWin) ;
					Sleep(1000); 
					return 10; 
				}  
			
			
		}
		else if(strlen(addUserWin.controls[3].text)>=10 ){
			CONTROL_T miniWin={245,300,200,80,"用户名长度须小于10位",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
			control_show(miniWin) ;
			Sleep(1000); 
			return 100; 
		}else if(strlen(addUserWin.controls[4].text)>=10 ){
			CONTROL_T miniWin={245,300,200,80,"密码长度须小于10位",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
			control_show(miniWin) ;
			Sleep(1000); 
			return 100; 
		}
		else{
			CONTROL_T miniWin={245,300,200,80,"选项不得为空",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
			control_show(miniWin) ;
			Sleep(1000); 
			return 100; 
		}
		
	
	}
	
	
	else if(addUserWin.current==7){
		return 10;
	}


}


//查询用户界面  101
int selectUserWin(){
    WINDOW_T selectUserWin={200,200,450,250,WHITE,4,{
        {205,205,120,50,"用户名搜索：",WHITE,WHITE,CYAN,LABEL,0}, //0
        {325,205,160,50,"",CYAN,LIGHTCYAN,WHITE,EDIT,1},//1
        {490,205,130,50,"查询",CYAN,LIGHTCYAN,WHITE,BUTTON,0},//2
        {321,505,130,50,"返回",CYAN,LIGHTCYAN,WHITE,BUTTON,0},//3
    }};
    
    cleanBk();
	
	
    window_show(selectUserWin); 
    //加载数据到表格
	static int pageNow=1; //当前页数 
	static int pageNum=1;   // 共几页 
	static int pageCount =3;//每页显示的数据条数 
	int count=0;			//用户总数 
	int i,j; 
	//显示表格
	TABLE_T table={220,270,400,140,4,4,{"ID","姓名","角色","状态"}}; 
	char roles[5][20]={"","管理员","仓储员","调度员","客服"};
	char states[2][10]={"不可用","可用"}; 
	
	//创建临时用户链表
	static LNode *tempList=initList();
	
	//查询数据
	static char buff[20]={0};
	int start;
	USER_T *p;
	

	//1.全部查询
	if(strlen(buff)==0){
		count=getListNodeCount(userList);
		pageNum=count%pageCount==0?count/pageCount : count/pageCount+1;
		start=(pageNow-1)*pageCount;
		
		memset(table.data,0,sizeof(table.data));
		
		for(i=0;i<3;i++){
			if(start+i >=count){
				//数据用完 
				break;
			}
			
			p=(USER_T *)findNode(userList, start+i);
			
			j=0;
			strcpy(table.data[i][j++],p->ID);
			strcpy(table.data[i][j++],p->name);
			strcpy(table.data[i][j++],roles[p->role]);
			strcpy(table.data[i][j++],states[p->state]);
		}
		
		
		
	} else{//条件查询 
		count=getListNodeCount(tempList);
		pageNum=count%pageCount==0?count/pageCount : count/pageCount+1;
		
		start=(pageNow-1)*pageCount;
		
		for(i=0;i<3;i++){
			if(start+i >=count){
				//数据用完 
				break;
			}
			
			p=(USER_T *)findNode(tempList, start+i);
			
			j=0;
			strcpy(table.data[i][j++],p->ID);
			strcpy(table.data[i][j++],p->name);
			strcpy(table.data[i][j++],roles[p->role]);
			strcpy(table.data[i][j++],states[p->state]);
	} 
		memset(buff,0,sizeof(buff));
}
	
	
	//显示表格
	table_show(table, pageNow, pageNum);
	selectUserWin=window_run(selectUserWin); 
	
	
	
	
	//查询
	if(selectUserWin.current==2){
		if(strlen(selectUserWin.controls[1].text)>0){
			strcpy(buff,selectUserWin.controls[1].text);
			printf("%s",buff);
			//释放链表
			freeList(tempList) ;
			//新建
			tempList=initList();
			
			memset(buff,0,sizeof(buff));
			
			for(int k=0;k<count;k++){
				p=(USER_T *)findNode(userList,k);
				if (strstr(p->name, selectUserWin.controls[1].text) != NULL){
					insertAtTail(tempList,p);
				}
			}
			pageNow=1;
		}
		
		return 101;
	}
	else if(selectUserWin.current==-1){//left key
		if(pageNow>1){
			pageNow--;
			return 101;
		}else{
			CONTROL_T miniWin={245,300,200,80,"已是第一页",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
			control_show(miniWin) ;
			Sleep(400);
			return 101 ; 
		}
	} else if(selectUserWin.current==-2){//right key
		if(pageNow<pageNum){
			pageNow++;
			return 101;
		}else{
			CONTROL_T miniWin={245,300,200,80,"已是最后一页",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
			control_show(miniWin) ;
			Sleep(400);
			return 101 ; 
		}
		
	} else if(selectUserWin.current==3){
		return 10;
	}

}



//密码重置 
int recPwdwin(){
	
	WINDOW_T recPwdwin={240,240,300,180,WHITE,4,{
		{245,250,80,50,"用户名:",WHITE,WHITE,CYAN,LABEL,0},     
		{330,250,200,50,"",CYAN,LIGHTCYAN,WHITE,EDIT,1},		
		{245,360,130,50,"重置",CYAN,LIGHTCYAN,WHITE,BUTTON,0},	
		{400,360,130,50,"返回",CYAN,LIGHTCYAN,WHITE,BUTTON,0},
	}} ;
	
	cleanBk();
	
	window_show(recPwdwin); 
	recPwdwin=window_run(recPwdwin);

	//重置按钮 
	if(recPwdwin.current==2){
		char name[20]={0};		
		//获取用户名 
		strcpy(name,recPwdwin.controls[1].text);

		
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
				//settextcolor(BLACK);
				CONTROL_T miniWin={245,300,200,80,"重置成功",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
				control_show(miniWin) ;
				
				
				
				//延时
				Sleep(1000);
				flag=1;
				return 10 ; 
			}
			
		} 
		if(flag==0){
				//弹窗 
				//settextcolor(BLACK);
				CONTROL_T miniWin={245,300,200,80,"用户不存在",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
				control_show(miniWin) ;
				
				//延时
				Sleep(1000);
				return 102;
			} 
		 
		
	}
	
	if(recPwdwin.current==3){
		return 10;
	}
	
	
}























