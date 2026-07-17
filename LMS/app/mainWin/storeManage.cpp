#include <graphics.h>		// 引用图形库头文件
#include <conio.h>
#include "../../View/control.h"
#include "../../Public/public.h"
#include "../../Public/file.h"
#include "../data.h"
#include "storeManage.h"


//12
int storeManageWin(){
	WINDOW_T storeManageWin={290,195,220,180,WHITE,4,{
		{300,200,200,40,"1、货物入库",LIGHTCYAN,CYAN,WHITE,BUTTON,1},
		{300,240,200,40,"2、货物出库",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,280,200,40,"3、库存管理",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,320,200,40,"4、返回上级",LIGHTCYAN,CYAN,WHITE,BUTTON},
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
			return 2;

		}
	
}

//210
int putin(){
	WINDOW_T putinWin={80,150,660,400,WHITE,6,{
        {90,160,100,50,"序号：",WHITE,WHITE,CYAN,LABEL,0},	//0
        {180,170,160,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,1},		//1
        {350,160,100,50,"货位：",WHITE,WHITE,CYAN,LABEL,0},	//2
        {440,170,160,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},		//3
        {200,520,130,45,"入库",CYAN,LIGHTCYAN,WHITE,BUTTON,0},//4
       // {360,520,130,45,"驳回",CYAN,LIGHTCYAN,WHITE,BUTTON,0},	
        {520,520,130,45,"返回",CYAN,LIGHTCYAN,WHITE,BUTTON,0},	//5
    }};

	cleanBk();
    window_show(putinWin);
    
    
    static int pageNow=1;
    static int pageNum=1;
    static int pageCount=4;
    static int isSearch=0;
    LNode *tempList=initList();
    static char buffID[20]={0};
    static char buffName[20]={0};

    TABLE_T table={90,220,640,250,4,4,{"序号","货物名称","货物类型","单号"}};
    char states[6][10]={"待审核","待出库","运输中","已送达","已驳回","待运输"};
	//1-普通2-易碎3-冷链4-危险品
	char type[4][10]={"普通","易碎","冷链","危险品"};
   
    OBJECT_T *p;
    int count, start, i, j;
    
    for(int k=0;k<getListNodeCount(objectList);k++){
        p=(OBJECT_T *)findNode(objectList,k);
        if(p && p->state==2){
        	insertAtTail(tempList,p);
        }
    }


    count=getListNodeCount(tempList);
    pageNum=(count==0)?1:(count%pageCount==0?count/pageCount:count/pageCount+1);
    if(pageNow>pageNum) pageNow=pageNum;
    if(pageNow<1) pageNow=1;
    start=(pageNow-1)*pageCount;

    memset(table.data,0,sizeof(table.data));
    for(i=0;i<pageCount;i++){
        if(start+i>=count) break;
        p=(OBJECT_T *)findNode(tempList,start+i);
        if(p==NULL) break;

        j=0;
        char buf[20];
        sprintf(buf,"%d",start+i+1);
        strcpy(table.data[i][j++], buf);
        strcpy(table.data[i][j++], p->object);
        strcpy(table.data[i][j++], type[p->type-1]);
        strcpy(table.data[i][j++], p->ID);
    }
										  
       
	
    table_show(table,pageNow,pageNum);
    putinWin=window_run(putinWin);

    if(putinWin.current==4 ){
        // 入库
        if(strlen(putinWin.controls[1].text)==0||strlen(putinWin.controls[3].text)==0){
            CONTROL_T miniWin={245,300,200,80,"请输入序号和货位",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(1000);
            return 210;
        }

        int targetIndex=-1;
        OBJECT_T *target=NULL;
        int k = atoi(putinWin.controls[1].text);
        target=(OBJECT_T *)findNode(tempList,k-1);
        if(target==NULL){
            CONTROL_T miniWin={245,300,200,80,"未找到待出库订单",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(1000);
            return 210;
        }
        
        for(int n=0;n<getListNodeCount(objectList);n++){
            p=(OBJECT_T *)findNode(objectList,n);
            if(p!=NULL && strcmp(p->ID, target->ID) == 0){
                target=p;
                targetIndex=n;
                break;
            }
        }
        target->state=6;
        target->transport_state=0; 
        strcpy(target->pos, putinWin.controls[3].text);
        DateTime dt = getDateTime();
		sprintf(target->time, "%04d-%02d-%02d ",dt.year, dt.month, dt.day);
		
        file_update(object_fp, sizeof(OBJECT_T), target, targetIndex * sizeof(OBJECT_T));
        CONTROL_T miniWin={245,300,250,80,"审核通过，状态更新为待运输",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
        control_show(miniWin);
        Sleep(1000);
        return 210;

        
    }
    else if(putinWin.current==5){
        
        if(p1->role==1) return 12;
		if(p1->role==2) return 4;
    }
    else if(putinWin.current==-1){
        if(pageNow>1){
            pageNow--;
        } else {
            CONTROL_T miniWin={245,300,200,80,"已是第一页",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(400);
        }
        return 210;
    }
    else if(putinWin.current==-2){
        if(pageNow<pageNum){
            pageNow++;
        } else {
            CONTROL_T miniWin={245,300,200,80,"已是最后一页",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(400);
        }
        return 210;
    }

    return 210;
	
	
	
} 

//211
int putout(){
	WINDOW_T putoutWin={80,150,660,360,WHITE,6,{
        {90,160,100,50,"序号：",WHITE,WHITE,CYAN,LABEL,0},	//0
        {180,170,160,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,1},		//1
        {350,160,100,50,"经办人：",WHITE,WHITE,CYAN,LABEL,0},	//2
        {440,170,160,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},		//3
        {200,520,130,45,"出库",CYAN,LIGHTCYAN,WHITE,BUTTON,0},//4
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
    LNode *tempList=initList();
    static char buffID[100]={0};
    static char buffName[20]={0};

    TABLE_T table={90,220,640,250,4,4,{"序号","货物名称","货物类型","单号"}};
    char states[6][10]={"待审核","待出库","运输中","已送达","已驳回","待运输"};
	//1-普通2-易碎3-冷链4-危险品
	char type[4][10]={"普通","易碎","冷链","危险品"};
   
    OBJECT_T *p;
    int count, start, i, j;
    
    for(int k=0;k<getListNodeCount(objectList);k++){
        p=(OBJECT_T *)findNode(objectList,k);
        if(p && p->state==3&&p->transport_state==1){//找运输中订单 
        	insertAtTail(tempList,p);
        }
    }


    count=getListNodeCount(tempList);
    pageNum=(count==0)?1:(count%pageCount==0?count/pageCount:count/pageCount+1);
    if(pageNow>pageNum) pageNow=pageNum;
    if(pageNow<1) pageNow=1;
    start=(pageNow-1)*pageCount;

    memset(table.data,0,sizeof(table.data));
    for(i=0;i<pageCount;i++){
        if(start+i>=count) break;
        p=(OBJECT_T *)findNode(tempList,start+i);
        if(p==NULL) break;

        j=0;
        char buf[20];
        sprintf(buf,"%d",start+i+1);
        strcpy(table.data[i][j++], buf);
        strcpy(table.data[i][j++], p->object);
        strcpy(table.data[i][j++], type[p->type-1]);
        strcpy(table.data[i][j++], p->ID);
    }
										  
       
	
    table_show(table,pageNow,pageNum);
    putoutWin=window_run(putoutWin);

    if(putoutWin.current==4 ){
        // 出库
        if(strlen(putoutWin.controls[1].text)==0||strlen(putoutWin.controls[3].text)==0){
            CONTROL_T miniWin={245,300,200,80,"请输入序号和经办人",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(1000);
            return 211;
        }

        int targetIndex=-1;
        OBJECT_T *target=NULL;
        int k = atoi(putoutWin.controls[1].text);
        target=(OBJECT_T *)findNode(tempList,k-1);
        if(target==NULL){
            CONTROL_T miniWin={245,300,200,80,"未找到待出库订单",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(1000);
            return 211;
        }
        
        for(int n=0;n<getListNodeCount(objectList);n++){
            p=(OBJECT_T *)findNode(objectList,n);
            if(p!=NULL && strcmp(p->ID, target->ID) == 0){
                target=p;
                targetIndex=n;
                break;
            }
        }
        target->transport_state=1;   //运输中 
        strcpy(target->resperson, putoutWin.controls[3].text);
        DateTime dt = getDateTime();
		sprintf(target->timeout, "%04d-%02d-%02d ",dt.year, dt.month, dt.day);
		
        file_update(object_fp, sizeof(OBJECT_T), target, targetIndex * sizeof(OBJECT_T));
        CONTROL_T miniWin={245,300,200,80,"审核通过，状态更新为运输中",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
        control_show(miniWin);
        strcpy(resper, putoutWin.controls[3].text);
        Sleep(1000);
        return 211;

        
    }
    else if(putoutWin.current==5){
        if(p1->role==1) return 12;
		if(p1->role==2) return 4;
    }
    else if(putoutWin.current==-1){
        if(pageNow>1){
            pageNow--;
        } else {
            CONTROL_T miniWin={245,300,200,80,"已是第一页",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(400);
        }
        return 211;
    }
    else if(putoutWin.current==-2){
        if(pageNow<pageNum){
            pageNow++;
        } else {
            CONTROL_T miniWin={245,300,200,80,"已是最后一页",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(400);
        }
        return 211;
    }

    return 211;
	
	
	
} 


//212
int storemanage(){
	WINDOW_T storemanageWin={80,150,660,360,WHITE,8,{
        {90,160,100,50,"货物名称：",WHITE,WHITE,CYAN,LABEL,0}, //0
        {180,170,100,40,"",CYAN,LIGHTCYAN,WHITE,EDIT,1},//1
        {280,160,100,50,"货物类型：",WHITE,WHITE,CYAN,LABEL,0}, //2
        {380,165,110,40,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},//3
        {490,160,100,50,"货位编号：",WHITE,WHITE,CYAN,LABEL,0}, //4
        {580,170,50,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},//5
        {640,165,70,45,"查询",CYAN,LIGHTCYAN,WHITE,BUTTON,0},//6
        {321,525,130,45,"返回",CYAN,LIGHTCYAN,WHITE,BUTTON,0},//7
    }};

    cleanBk();
    window_show(storemanageWin);

    static int pageNow=1;
    static int pageNum=1;
    static int pageCount=3;
    int count=0;
    int i,j;
    TABLE_T table={90,220,640,250,4,5,{"名称","类型","数量","存储货位","入库时间"}};
    char states[6][10]={"待审核","待出库","运输中","已送达","已驳回","待运输"};
    char type[4][10]={"普通","易碎","冷链","危险品"};

    LNode *tempList=initList();
    LNode *tempList0=initList();
    static char buff[20]={0};
    static int isSearch=0;   // 0=全部  1=条件查询
    int start;
    OBJECT_T *p;
    LNode *srcList;
    
    
    for(int k=0;k<getListNodeCount(objectList);k++){
        p=(OBJECT_T *)findNode(objectList,k);
        if(p && p->state==6){
        	insertAtTail(tempList0,p);
        }
    }

    if(isSearch){
        srcList=tempList;
    }else{
        srcList=tempList0;
    }

    count=getListNodeCount(srcList);
    pageNum=(count==0)?1:(count%pageCount==0?count/pageCount:count/pageCount+1);
    if(pageNow>pageNum) pageNow=pageNum;
    if(pageNow<1) pageNow=1;
    start=(pageNow-1)*pageCount;

    memset(table.data,0,sizeof(table.data));

    for(i=0;i<pageCount;i++){
        if(start+i>=count){
            break;
        }
        p=(OBJECT_T *)findNode(srcList,start+i);
        if(p==NULL) break;

        j=0;
        strcpy(table.data[i][j++],p->object);
        strcpy(table.data[i][j++],type[p->type-1]);
        char buf[20];
        sprintf(buf,"%d",p->num);
        strcpy(table.data[i][j++],buf);
        strcpy(table.data[i][j++],p->pos);
        strcpy(table.data[i][j++],p->time);
    }

    table_show(table,pageNow,pageNum);
    storemanageWin=window_run(storemanageWin);

    if(storemanageWin.current==6){
        if(strlen(storemanageWin.controls[1].text)>0 ){
            strcpy(buff,storemanageWin.controls[1].text);

            clearListKeepData(tempList0);

            for(int k=0;k<getListNodeCount(objectList);k++){
                p=(OBJECT_T *)findNode(objectList,k);
                if(p!=NULL && strcmp(p->name, buff) == 0){
                    insertAtTail(tempList,p);
                }
            }
            isSearch=1;
            pageNow=1;
        }
        else if(strlen(storemanageWin.controls[3].text)>0 && strlen(storemanageWin.controls[1].text)==0){
        	strcpy(buff,storemanageWin.controls[3].text);

            clearListKeepData(tempList);

            for(int k=0;k<getListNodeCount(objectList);k++){
                p=(OBJECT_T *)findNode(objectList,k);
                if(p && strstr(type[p->type-1], buff)){
                    insertAtTail(tempList,p);
                }
            }
            isSearch=1;
            pageNow=1;
        	
		}else if(strlen(storemanageWin.controls[5].text)>0 && strlen(storemanageWin.controls[3].text)==10 && strlen(storemanageWin.controls[1].text)==0){
        	strcpy(buff,storemanageWin.controls[5].text);

            clearListKeepData(tempList);

            for(int k=0;k<getListNodeCount(objectList);k++){
                p=(OBJECT_T *)findNode(objectList,k);
                if(p && strstr(p->pos, buff)){
                    insertAtTail(tempList,p);
                }
            }
            isSearch=1;
            pageNow=1;
        	
		}
	
    	else{
            clearListKeepData(tempList);
            isSearch=0;
            buff[0]='\0';
            pageNow=1;
        }
        return 212;
    }
    else if(storemanageWin.current==-1){
        if(pageNow>1){
            pageNow--;
            return 212;
        }else{
            CONTROL_T miniWin={245,300,200,80,"已是第一页",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(400);
            return 212;
        }
    }
    else if(storemanageWin.current==-2){
        if(pageNow<pageNum){
            pageNow++;
            return 212;
        }else{
            CONTROL_T miniWin={245,300,200,80,"已是最后一页",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(400);
            return 212;
        }
    }
    else if(storemanageWin.current==7){
        if(p1->role==1) return 12;
		if(p1->role==2) return 4;
    }

    return 212;
	
	
	
}


