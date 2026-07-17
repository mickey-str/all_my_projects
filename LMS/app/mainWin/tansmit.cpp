#include <graphics.h>
#include <conio.h>
#include "../../View/control.h"
#include "../../Public/public.h"
#include "../../Public/file.h"
#include "../data.h"
#include "tansmit.h"


//13
int tansmitManageWin(){
	WINDOW_T tansmitManageWin={290,195,220,180,WHITE,4,{
		{300,200,200,40,"1、运输调度和跟踪",LIGHTCYAN,CYAN,WHITE,BUTTON,1},
		{300,240,200,40,"2、车辆管理",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,280,200,40,"3、司机管理",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,320,200,40,"4、返回上级",LIGHTCYAN,CYAN,WHITE,BUTTON},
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
            return 13;
            
		}
		else if(tansmitManageWin.current==2){
			CONTROL_T mini={245,300,200,80,"选做，空",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(mini);
            Sleep(1000);
            if (p1->role==1) return 13;
            if (p1->role==3) return 5;
		}
		else if(tansmitManageWin.current==3){
		
			return 2;
		}
	return 13; 
	
}

static const char *transport_state_text[] = {
    "未调度","已出发","已到达中转站","已送达","异常"
};
static const char *getTransportStateText(int state) {
    if (state < 0 || state >= 5) return "未调度";
    return transport_state_text[state];
}

static void makeDispatchID(char *buf) {
    DateTime dt = getDateTime();
    sprintf(buf, "DT%04d%02d%02d%03d",
            dt.year, dt.month, dt.day,
            getListNodeCount(objectList) + 1);
}

//310 
int transfollow(){
	WINDOW_T transfollow={5,150,790,420,WHITE,15,{
        {90,160,35,60,"序号:",WHITE,WHITE,CYAN,LABEL,0},
        {140,170,40,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,1}, 			//1 
        {190,160,35,60,"车辆:",WHITE,WHITE,CYAN,LABEL,0},
        {230,170,60,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//3
        {310,160,35,60,"司机:",WHITE,WHITE,CYAN,LABEL,0},
        {360,170,70,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//5
        {450,160,35,60,"线路:",WHITE,WHITE,CYAN,LABEL,0},
        {500,170,200,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//7
        {90,500,100,50,"预计发车:",WHITE,WHITE,CYAN,LABEL,0},
        {170,510,90,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//9
        {90,530,120,50,"预计到达:",WHITE,WHITE,CYAN,LABEL,0},
        {170,540,90,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//11
        {300,520,130,45,"生成调度单",CYAN,LIGHTCYAN,WHITE,BUTTON,0},//12
        {440,520,130,45,"更新运输状态",CYAN,LIGHTCYAN,WHITE,BUTTON,0},//13 
		{580,520,130,45,"返回",CYAN,LIGHTCYAN,WHITE,BUTTON,0},		//14
    }};

    cleanBk();
    window_show(transfollow);

    static int pageNow=1;
    static int pageNum=1;
    static int pageCount=3;
    LNode *tempList = initList();
    OBJECT_T *p;
    int count, start, i, j;

    for(int k=0;k<getListNodeCount(objectList);k++){
        p=(OBJECT_T *)findNode(objectList,k);
        if(p && p->state==6 && p->transport_state==0){//待运输订单 
            insertAtTail(tempList,p);
        }
    }

    count=getListNodeCount(tempList);
    pageNum=(count==0)?1:(count%pageCount==0?count/pageCount:count/pageCount+1);
    if(pageNow>pageNum) pageNow=pageNum;
    if(pageNow<1) pageNow=1;
    start=(pageNow-1)*pageCount;

    TABLE_T table={10,220,780,250,4,5,{"序号","货物名称","发货地址","收货地址","订单号"}};
    memset(table.data,0,sizeof(table.data));

    char typeText[4][10]={"普通","易碎","冷链","危险品"};
    for(i=0;i<pageCount;i++){
        if(start+i>=count) break;
        p=(OBJECT_T *)findNode(tempList,start+i);
        if(p==NULL) break;
        j=0;
        char buf[20];
        sprintf(buf,"%d",start+i+1);
        strcpy(table.data[i][j++], buf);
        strcpy(table.data[i][j++], p->object);
        strcpy(table.data[i][j++], p->place_of_dispatch);
        strcpy(table.data[i][j++], p->delivery_address);
//        char buf2[20];
//        sprintf(buf2,"%.2f",p->weight);
        strcpy(table.data[i][j++],p->ID);
    }

    table_show(table,pageNow,pageNum);
    transfollow = window_run(transfollow);

    if(transfollow.current==12){
        if(strlen(transfollow.controls[1].text)==0 ||
           strlen(transfollow.controls[3].text)==0 ||
           strlen(transfollow.controls[5].text)==0 ||
           strlen(transfollow.controls[7].text)==0 ||
           strlen(transfollow.controls[9].text)==0 ||
           strlen(transfollow.controls[11].text)==0 ){
            CONTROL_T mini={245,300,200,80,"请填写完整调度信息",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(mini);
            Sleep(1000);
            return 310;
        }

        int index = atoi(transfollow.controls[1].text);
        OBJECT_T *target = (OBJECT_T *)findNode(tempList,index-1);
        if(target==NULL){
            CONTROL_T mini={245,300,200,80,"未找到待运输订单",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(mini);
            Sleep(1000);
            return 310;
        }
        int n;

        for(n=0;n<getListNodeCount(objectList);n++){
            p=(OBJECT_T *)findNode(objectList,n);
            if(p && strcmp(p->ID,target->ID)==0){
                target=p;
                break;
            }
        }

        makeDispatchID(target->dispatchID);
        strcpy(target->vehicle, transfollow.controls[3].text);
        strcpy(target->driver, transfollow.controls[5].text);
        strcpy(target->route, transfollow.controls[7].text);
        strcpy(target->plan_depart, transfollow.controls[9].text);
        strcpy(target->plan_arrive, transfollow.controls[11].text);
        target->transport_state = 1; // 已生成调度单，但未出发
        target->state = 3; // 同步订单状态运输中 

        file_update(object_fp, sizeof(OBJECT_T), target, n * sizeof(OBJECT_T));

        CONTROL_T mini={245,300,200,80,"调度单已生成，运输中",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
        control_show(mini);
        Sleep(1000);
        return 310;
	    }
	    else if(transfollow.current==14){
	        if(p1->role==1) return 13;
			if(p1->role==3) return 5;
	    }
	    else if(transfollow.current==-1){
	        if(pageNow>1) pageNow--;
	        return 310;
	    }
	    else if(transfollow.current==-2){
	        if(pageNow<pageNum) pageNow++;
	        return 310;
	    }else if(transfollow.current==13){
			return 311;
	    }
    


    return 310;
	
} 

//311 
int updattrans(){
	WINDOW_T win={5,150,790,420,WHITE,8,{
    {60,160,100,50,"调度单号号：",WHITE,WHITE,CYAN,LABEL,0},
    {180,170,160,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,1},
    {360,140,360,50,"运输状态:(中转站,已送达,异常)",WHITE,WHITE,CYAN,LABEL,0},
    {400,180,150,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},
    {90,520,100,50,"异常原因：",WHITE,WHITE,CYAN,LABEL,0},
    {180,530,300,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},
    {500,520,110,45,"更新状态",CYAN,LIGHTCYAN,WHITE,BUTTON,0},  //6
    {620,520,110,45,"返回",CYAN,LIGHTCYAN,WHITE,BUTTON,0},
    }};

    cleanBk();
    window_show(win);
    

    static int pageNow=1;
    static int pageNum=1;
    static int pageCount=3;
    LNode *tempList=initList();
    OBJECT_T *p;
    int count, start, i, j;

    for(int k=0;k<getListNodeCount(objectList);k++){
        p=(OBJECT_T *)findNode(objectList,k);
        if(p && p->state==3 &&p->transport_state==1){
            insertAtTail(tempList,p);
        }
    }

    count=getListNodeCount(tempList);
    pageNum=(count==0)?1:(count%pageCount==0?count/pageCount:count/pageCount+1);
    if(pageNow>pageNum) pageNow=pageNum;
    if(pageNow<1) pageNow=1;
    start=(pageNow-1)*pageCount;

    TABLE_T table={10,220,780,250,4,5,{"订单号","调度单号","车辆","司机","状态"}};
    memset(table.data,0,sizeof(table.data));

    for(i=0;i<pageCount;i++){
        if(start+i>=count) break;
        p=(OBJECT_T *)findNode(tempList,start+i);
        if(p==NULL) break;
        j=0;
//        char buf[20];
//        sprintf(buf,"%d",start+i+1);
        strcpy(table.data[i][j++], p->ID);
        strcpy(table.data[i][j++], p->dispatchID);
        strcpy(table.data[i][j++], p->vehicle);
        strcpy(table.data[i][j++], p->driver);
        strcpy(table.data[i][j++], getTransportStateText(p->transport_state));
    }

    table_show(table,pageNow,pageNum);
    win = window_run(win);

    if(win.current==6){
        if(strlen(win.controls[1].text)==0){
            CONTROL_T mini={245,300,200,80,"请输入调度单号",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(mini);
            Sleep(1000);
            return 311;
        }

        int index=atoi(win.controls[1].text);
        OBJECT_T *target=(OBJECT_T *)findNode(tempList,index-1);
        if(target==NULL){
            CONTROL_T mini={245,300,200,80,"未找到运输订单",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(mini);
            Sleep(1000);
            return 311;
        }

        int newState=0;
        if(strcmp(win.controls[3].text,"中转站")==0) newState=2;
        else if(strcmp(win.controls[3].text,"已送达")==0) newState=3;
        else if(strcmp(win.controls[3].text,"异常")==0) newState=4;
        else {
        	CONTROL_T mini={245,300,200,80,"填写错误",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(mini);
            Sleep(1000);
            return 311;
		}

        if(newState==4 && strlen(win.controls[5].text)==0){
            CONTROL_T mini={245,300,200,80,"异常状态必须填写原因",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(mini);
            Sleep(1000);
            return 311;
        }

		int n;
        for(n=0;n<getListNodeCount(objectList);n++){
            p=(OBJECT_T *)findNode(objectList,n);
            if(p && strcmp(p->dispatchID,target->dispatchID)==0){
                target=p;
                break;
            }
        }

        target->transport_state=newState;
        if(newState==4){
            strcpy(target->exception_reason, win.controls[5].text);
        }
       
        file_update(object_fp, sizeof(OBJECT_T), target, n * sizeof(OBJECT_T));

        CONTROL_T mini={245,300,200,80,"运输状态已更新",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
        control_show(mini);
        Sleep(1000);
        return 311;
    }
    else if(win.current==7){
        return 310;
    }
    else if(win.current==-1){
        if(pageNow>1) pageNow--;
        return 311;
    }
    else if(win.current==-2){
        if(pageNow<pageNum) pageNow++;
        return 311;
    }

    return 311;
	
	
	
	
}




