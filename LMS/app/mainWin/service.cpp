#include <graphics.h>		// 引用图形库头文件
#include <conio.h>
#include <stdlib.h>
#include "../../View/control.h"
#include "../../Public/public.h"
#include "../../Public/file.h"
#include "../data.h"
#include "service.h"

//15
int serviceWin(){
	WINDOW_T serviceWin={290,195,220,180,WHITE,4,{
		{300,200,200,40,"1、客户咨询",LIGHTCYAN,CYAN,WHITE,BUTTON,1},
		{300,240,200,40,"2、咨询查询",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,280,200,40,"3、订单反馈",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,320,200,40,"4、返回",LIGHTCYAN,CYAN,WHITE,BUTTON},
		}};
	
	cleanBk();
	show_userName(p1);
	window_show(serviceWin); 
	serviceWin=window_run(serviceWin);


	if(serviceWin.current==0){
		return 410;
	}else if(serviceWin.current==1){
		
		return 411; 
	}
	else if(serviceWin.current==2){
		return 412; 
	}else if(serviceWin.current==3){
		return 2; 
	}
}




//410
int questionWin(){
	
	DateTime datetime;
	datetime=getDateTime();
	char str[100]={0};
	sprintf(str,"%04d-%02d-%02d %02d:%02d",datetime.year, datetime.month, datetime.day,datetime.hour,datetime.minute);
	char str1[100]={0};
	sprintf(str1,"%04d%02d%02d%02d%02d",datetime.year, datetime.month, datetime.day,datetime.hour,datetime.minute);
	
	WINDOW_T addOrderWin={90,143,500,355,WHITE,12,{
	    {100,140,100,32,"咨询时间：",WHITE,WHITE,CYAN,LABEL,0}, //0
	    {205,140,230,32,"",WHITE,WHITE,CYAN,LABEL,0},
	    {100,172,100,32,"客户姓名：",WHITE,WHITE,CYAN,LABEL,0}, //0
	    {205,172,230,32,"",CYAN,LIGHTCYAN,WHITE,EDIT,1},			//3
	    {100,204,100,32,"联系电话：",WHITE,WHITE,CYAN,LABEL,0}, //0
	    {205,204,230,32,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//5
	    {100,236,200,32,"咨询内容（<100字）：",WHITE,WHITE,CYAN,LABEL,0}, //0
	    {100,268,480,101,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//7
	    {100,360,200,32,"咨询结果（<100字）：",WHITE,WHITE,CYAN,LABEL,0}, //0
	    {100,400,480,80,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//9
	    {245,500,130,43,"提交",CYAN,LIGHTCYAN,WHITE,BUTTON,0}, //10
	    {390,500,130,43,"返回",CYAN,LIGHTCYAN,WHITE,BUTTON,0}, //11

	    
	}};
	strcpy(addOrderWin.controls[1].text, str);
	cleanBk();
	window_show(addOrderWin); 
	addOrderWin=window_run(addOrderWin);

	int flag=1;
	if(addOrderWin.current==10){
		if(addOrderWin.controls[3].text!='\0' && addOrderWin.controls[5].text!='\0' 
		&& addOrderWin.controls[7].text!='\0' && addOrderWin.controls[9].text!='\0'){
			if(strlen(addOrderWin.controls[3].text)>=10 ){
				CONTROL_T miniWin={245,300,200,80,"用户名长度须小于10位",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
				control_show(miniWin) ;
				flag=0;
				Sleep(1000); 
				return 410; 
			}
			if(strlen(addOrderWin.controls[7].text)>=100 || strlen(addOrderWin.controls[9].text)>=100 ){
				CONTROL_T miniWin={245,300,200,80,"输入长度须小于100位",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
				control_show(miniWin) ;
				Sleep(1000); 
				flag=0;
				return 410; 
				
			}
			if(strlen(addOrderWin.controls[5].text)>=12){
				CONTROL_T miniWin={245,300,200,80,"电话号码长度过长",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
				control_show(miniWin) ;
				Sleep(1000); 
				flag=0;
				return 410; 
				
			}
			if(flag){
				CUS_T *p=(CUS_T *)malloc(sizeof(CUS_T));
				strcpy(p->time,str1);
				strcpy(p->name,addOrderWin.controls[3].text);
				strcpy(p->tele,addOrderWin.controls[5].text);
				strcpy(p->question,addOrderWin.controls[7].text);
				strcpy(p->answer,addOrderWin.controls[7].text);
				
				
				insertAtTail(serviceList,p);//添加节点
				//写入文件
				file_add(service_fp,sizeof(CUS_T),p) ;
				
				//弹窗 
				CONTROL_T miniWin={245,300,200,80,"创建成功",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
				control_show(miniWin) ;
				Sleep(1000); 
				return 410; 
			} 
			
		} 
		else{
			//弹窗 
				CONTROL_T miniWin={245,300,200,80,"数据不得为空",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
				control_show(miniWin) ;
				Sleep(1000); 
				return 410; 
		} 
	
	
	}else if(addOrderWin.current==11 ){
		return 15; 
	}
		
	


}

//咨询查询  411
int questionshowWin(){
	
	CUS_T *p;
	CUS_T* target;
	char temp[32];
	char temp1[32];
	char temp2[32];
	WINDOW_T changeOrederWin={80,150,660,360,WHITE,6,{
        {90,160,100,50,"时间：",WHITE,WHITE,CYAN,LABEL,0}, //0
        {180,170,160,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,1},//1
        {360,160,100,50,"客户姓名：",WHITE,WHITE,CYAN,LABEL,0}, //2
        {460,170,100,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},//3
        {620,165,70,45,"查询",CYAN,LIGHTCYAN,WHITE,BUTTON,0},//4
        {321,525,130,45,"返回",CYAN,LIGHTCYAN,WHITE,BUTTON,0},//5
    }};

    cleanBk();
    window_show(changeOrederWin);
	
	
	static int pageNow=1;
    static int pageNum=1;
    static int pageCount=3;
    int count=0;
    int i,j;
    TABLE_T table={90,220,640,250,4,3,{"序号","时间","客户姓名"}};
    static char buff[25]={0};
    int start;


    count=getListNodeCount(serviceList);
    pageNum=(count==0)?1:(count%pageCount==0?count/pageCount:count/pageCount+1);
    if(pageNow>pageNum) pageNow=pageNum;
    if(pageNow<1) pageNow=1;
    start=(pageNow-1)*pageCount;

    memset(table.data,0,sizeof(table.data));

    for(i=0;i<pageCount;i++){
        if(start+i>=count){
            break;
        }
        p=(CUS_T *)findNode(serviceList,start+i);
        if(p==NULL) break;

        j=0;
       	char buf[20];
        sprintf(buf,"%d",start + i + 1);
        strcpy(table.data[i][j++], buf);
        strcpy(table.data[i][j++],p->time);
        strcpy(table.data[i][j++],p->name);
        
    }

    table_show(table,pageNow,pageNum);
    changeOrederWin=window_run(changeOrederWin);

	
	
	
	if(changeOrederWin.current==4){
	
		
	    int found = 0;
	    int c=getListNodeCount(serviceList);
        
		if(strlen(changeOrederWin.controls[1].text)>0 ){

		    for(int k=0; k<c; k++){
		        p = (CUS_T *)findNode(serviceList, k);
		        if(p && strcmp(p->time, changeOrederWin.controls[1].text) == 0){
		            target = p;
		            found = 1;
		            break;
		        }
		    }
		}
		else if(strlen(changeOrederWin.controls[3].text)>0 ){
			for(int k=0; k<c; k++){
		        p = (CUS_T *)findNode(serviceList, k);
		        if(p && strcmp(p->name, changeOrederWin.controls[3].text) == 0){
		            target = p;
		            found = 1;
		            break;
		        }
		    }
			
		}
		
	    if(found){
	        WINDOW_T Win={90,143,550,355,WHITE,11,{
		    {100,140,100,32,"咨询时间：",WHITE,WHITE,CYAN,LABEL,0}, //0
		    {205,140,230,32,"",BLACK,BLACK,BLACK,LABEL,0},
		    {100,172,100,32,"客户姓名：",WHITE,WHITE,CYAN,LABEL,0}, //0
		    {205,172,230,32,"",CYAN,LIGHTCYAN,BLACK,LABEL,1},			//3
		    {100,204,100,32,"联系电话：",WHITE,WHITE,CYAN,LABEL,0}, //0
		    {205,204,230,32,"",CYAN,LIGHTCYAN,BLACK,LABEL,0},			//5
		    {100,236,200,32,"咨询内容（<100字）：",WHITE,WHITE,CYAN,LABEL,0}, //0
		    {100,268,480,101,"",CYAN,LIGHTCYAN,BLACK,LABEL,0},			//7
		    {100,360,200,32,"咨询结果（<100字）：",WHITE,WHITE,CYAN,LABEL,0}, //0
		    {100,400,480,80,"",CYAN,LIGHTCYAN,BLACK,LABEL,0},			//9
		    {300,500,130,43,"返回",CYAN,LIGHTCYAN,WHITE,BUTTON,0}, //10
	
		    
		}};
			
		
			
			strcpy(Win.controls[1].text, target->time);
			strcpy(Win.controls[3].text, target->name);
			strcpy(Win.controls[5].text, target->tele);
			strcpy(Win.controls[7].text, target->question);
			strcpy(Win.controls[9].text, target->answer);
		
			cleanBk();
			window_show(Win); 
			Win=window_run(Win);
			
			if(Win.current==10){
				return 411;
			}
		
		
		}
	}
	else if(changeOrederWin.current==5 ){
		return 15; 
	}
		
	        
	
	
	else if(changeOrederWin.current==-1){
        if(pageNow>1){
            pageNow--;
        } else {
            CONTROL_T miniWin={245,300,200,80,"已是第一页",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(400);
        }
        return 410;
    }
    else if(changeOrederWin.current==-2){
        if(pageNow<pageNum){
            pageNow++;
        } else {
            CONTROL_T miniWin={245,300,200,80,"已是最后一页",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(400);
        }
        return 410;
    }

    return 410;
	
	
} 

//412
int orderrespose(){
	DateTime datetime;
	datetime=getDateTime();
	char str[100]={0};
	sprintf(str,"%04d-%02d-%02d %02d:%02d",datetime.year, datetime.month, datetime.day,datetime.hour,datetime.minute);
	WINDOW_T orderrespose={90,143,500,355,WHITE,7,{
	    {100,140,100,32,"关联订单",WHITE,WHITE,CYAN,LABEL,0}, //0
	    {300,150,230,32,"",CYAN,LIGHTCYAN,WHITE,EDIT,1},//1
	    {100,300,200,32,"相关问题（<100字）：",WHITE,WHITE,CYAN,LABEL,0}, //2
	    {300,200,230,200,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//3
	    {100,500,130,43,"信息跟踪",CYAN,LIGHTCYAN,WHITE,BUTTON,0},//4
	    {245,500,130,43,"提交",CYAN,LIGHTCYAN,WHITE,BUTTON,0}, //5
	    {390,500,130,43,"返回",CYAN,LIGHTCYAN,WHITE,BUTTON,0}, //6

	}};

	cleanBk();
	window_show(orderrespose); 
	orderrespose=window_run(orderrespose);

	int flag=1;
	if(orderrespose.current==5){
		if(orderrespose.controls[1].text!='\0' && orderrespose.controls[3].text!='\0' ){
			if(strlen(orderrespose.controls[1].text)!=16 ){
				CONTROL_T miniWin={245,300,200,80,"订单号长度须为16位",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
				control_show(miniWin) ;
				flag=0;
				Sleep(1000); 
				return 412; 
			}
			if(strlen(orderrespose.controls[3].text)>=100 ){
				CONTROL_T miniWin={245,300,200,80,"输入长度须小于100位",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
				control_show(miniWin) ;
				Sleep(1000); 
				flag=0;
				return 412; 
				
			}
			if(flag){
				CUS_T *p=(CUS_T *)malloc(sizeof(CUS_T));
				strcpy(p->time,str);
				strcpy(p->answer,orderrespose.controls[1].text);//存订单号 
				strcpy(p->question,orderrespose.controls[3].text);
				p->state=1;
				
				insertAtTail(orderreposeList,p);//添加节点
				//写入文件
				file_add(orderrepose_fp,sizeof(CUS_T),p) ;
				
				//弹窗 
				CONTROL_T miniWin={245,300,200,80,"创建成功",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
				control_show(miniWin) ;
				Sleep(1000); 
				return 412; 
			} 
			
		} 
		else{
			//弹窗 
				CONTROL_T miniWin={245,300,200,80,"数据不得为空",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
				control_show(miniWin) ;
				Sleep(1000); 
				return 410; 
		} 
	
	
	}else if(orderrespose.current==6){
		return 15; 
	}else if(orderrespose.current==4){
		return 413; 
	}
	
	
}

//413
int followrespon(){
	WINDOW_T putoutWin={80,150,660,500,WHITE,6,{
        {90,160,100,50,"序号：",WHITE,WHITE,CYAN,LABEL,0},	//0
        {180,170,160,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,1},		//1
        {400,140,150,50,"状态：（已受理,已完成）",WHITE,WHITE,CYAN,LABEL,0},	//2
        {440,180,160,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},		//3
        {200,520,130,45,"更新",CYAN,LIGHTCYAN,WHITE,BUTTON,0},//4
       // {360,520,130,45,"驳回",CYAN,LIGHTCYAN,WHITE,BUTTON,0},	
        {520,520,130,45,"返回",CYAN,LIGHTCYAN,WHITE,BUTTON,0},	//5
    }};
    
    
    static char resper[20]={0};
    
    if (resper[0] != '\0') {
    strcpy(putoutWin.controls[3].text, resper);
	}	

	cleanBk();
    window_show(putoutWin);
    
    
    
    static int pageNow=1;
    static int pageNum=1;
    static int pageCount=4;
    static int isSearch=0;
//    LNode *tempList=initList();
    static char buffID[100]={0};
    static char buffName[20]={0};

    TABLE_T table={90,220,640,250,4,4,{"序号","订单号","反馈问题","状态"}};
    char states[3][10]={"待处理","已受理","已完成"};

   
    CUS_T *p;
    int count, start, i, j,c;
    c=getListNodeCount(orderreposeList);
//    for(int k=0;k<c;k++){
//        p=(CUS_T *)findNode(orderreposeList,k);
//        if(p && p->state==6){//找待运输订单 
//        	insertAtTail(tempList,p);
//        }
//    }


    count=getListNodeCount(orderreposeList);
    pageNum=(count==0)?1:(count%pageCount==0?count/pageCount:count/pageCount+1);
    if(pageNow>pageNum) pageNow=pageNum;
    if(pageNow<1) pageNow=1;
    start=(pageNow-1)*pageCount;

    memset(table.data,0,sizeof(table.data));
    for(i=0;i<pageCount;i++){
        if(start+i>=count) break;
        p=(CUS_T *)findNode(orderreposeList,start+i);
        if(p==NULL) break;

        j=0;
        char buf[20];
        sprintf(buf,"%d",start+i+1);
        strcpy(table.data[i][j++], buf);
        strcpy(table.data[i][j++], p->answer);
        strcpy(table.data[i][j++], p->question);
        strcpy(table.data[i][j++], states[p->state-1]);
    }
										  
       
	
    table_show(table,pageNow,pageNum);
    putoutWin=window_run(putoutWin);

    if(putoutWin.current==4 ){
        
        if(strlen(putoutWin.controls[1].text)==0||strlen(putoutWin.controls[3].text)==0){
            CONTROL_T miniWin={245,300,200,80,"请输入序号和状态",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(1000);
            return 413;
        }

        int targetIndex=-1;
        CUS_T *target=NULL;
        int k = atoi(putoutWin.controls[1].text);
        target=(CUS_T *)findNode(orderreposeList,k-1);
        if(target==NULL){
            CONTROL_T miniWin={245,300,200,80,"未找到待出库订单",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(1000);
            return 413;
        }
        
        for(int n=0;n<c;n++){
            p=(CUS_T *)findNode(orderreposeList,n);
            if(p!=NULL && strcmp(p->answer, target->answer) == 0){
                target=p;
                targetIndex=n;
                break;
            }
        }
	    if(strcmp(putoutWin.controls[3].text,"已受理") == 0) target->state=2;
	    else if(strcmp(putoutWin.controls[3].text,"已完成") == 0) target->state=3;
	    else{
	    	CONTROL_T miniWin={245,300,200,80,"输入错误",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
        	control_show(miniWin);	
        	Sleep(1000);
        	return 413;
		}
//        strcpy(target->question, putoutWin.controls[3].text);
        
        file_update(orderrepose_fp, sizeof(CUS_T), target, targetIndex * sizeof(CUS_T));
        CONTROL_T miniWin={245,300,200,80,"状态更新成功",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
        control_show(miniWin);
        strcpy(resper, putoutWin.controls[3].text);
        Sleep(1000);
        return 413;

        
    }
    else if(putoutWin.current==5){
        return 412;
    }
    else if(putoutWin.current==-1){
        if(pageNow>1){
            pageNow--;
        } else {
            CONTROL_T miniWin={245,300,200,80,"已是第一页",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(400);
        }
        return 413;
    }
    else if(putoutWin.current==-2){
        if(pageNow<pageNum){
            pageNow++;
        } else {
            CONTROL_T miniWin={245,300,200,80,"已是最后一页",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(400);
        }
        return 413;
    }

    return 413;
	
	
	
	
}

















