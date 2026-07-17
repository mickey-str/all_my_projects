#include "orderManage.h"
#include <graphics.h>		// 引用图形库头文件
#include <conio.h>
#include <stdlib.h>
#include "../../View/control.h"
#include "../../Public/public.h"
#include "../../Public/file.h"
#include "../data.h"

//11
int order_manage_Win(){
	WINDOW_T order_manage_Win={290,195,220,250,WHITE,6,{
		{300,200,200,40,"1、创建订单",LIGHTCYAN,CYAN,WHITE,BUTTON,1},
		{300,240,200,40,"2、订单审核",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,280,200,40,"3、订单查询",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,320,200,40,"4、订单修改",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,360,200,40,"5、订单跟踪",LIGHTCYAN,CYAN,WHITE,BUTTON},
		{300,400,200,40,"6、返回上级",LIGHTCYAN,CYAN,WHITE,BUTTON},
		}};
		
	
		cleanBk();
		show_userName(p1);
		window_show(order_manage_Win); 
		order_manage_Win=window_run(order_manage_Win);
	
	
		if(order_manage_Win.current==0){
			return 110;
		}else if(order_manage_Win.current==1){
			return 112;
		}
		else if(order_manage_Win.current==2){
			return 111;
		}
		else if(order_manage_Win.current==3){
			return 113;
		}
		else if(order_manage_Win.current==4){
			return 114;
		}
		else if(order_manage_Win.current==5){
			return 2;
		}
	
}

//创建订单界面 
int addOrderWin(){
	
	DateTime datetime;
	datetime=getDateTime();
	char str[100]={0};
	sprintf(str,"WL%04d%02d%02d%06d",datetime.year, datetime.month, datetime.day,getListNodeCount(objectList)+1);
	
	WINDOW_T addOrderWin={90,143,350,355,WHITE,24,{
	    {100,140,100,32,"订单号：",WHITE,WHITE,CYAN,LABEL,0}, //0
	    {205,140,230,32,"",WHITE,WHITE,CYAN,LABEL,0},
	    {100,172,100,32,"客户姓名：",WHITE,WHITE,CYAN,LABEL,0}, //0
	    {205,172,230,32,"",CYAN,LIGHTCYAN,WHITE,EDIT,1},			//3
	    {100,204,100,32,"联系电话：",WHITE,WHITE,CYAN,LABEL,0}, //0
	    {205,204,230,32,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//5
	    {100,236,100,32,"客户地址：",WHITE,WHITE,CYAN,LABEL,0}, //0
	    {205,236,230,32,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//7
	    {100,268,100,32,"货物名称：",WHITE,WHITE,CYAN,LABEL,0}, //0
	    {205,268,230,32,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//9
	    {100,300,100,32,"货物类型：",WHITE,WHITE,CYAN,LABEL,0}, //0
	    {205,300,230,32,"选择类型,普通,易碎,冷链,危险品",CYAN,LIGHTCYAN,WHITE,SLECT,0},
	    {100,332,100,32,"货物重量：",WHITE,WHITE,CYAN,LABEL,0}, //0
	    {205,332,230,32,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//13
	    {100,364,100,32,"货物数量：",WHITE,WHITE,CYAN,LABEL,0}, //0
	    {205,364,230,32,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//15
	    {100,396,100,32,"货物体积：",WHITE,WHITE,CYAN,LABEL,0}, //0
	    {205,396,230,32,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//17
	    {100,428,100,32,"发货地址：",WHITE,WHITE,CYAN,LABEL,0}, //0
	    {205,428,230,32,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//19
	    {100,460,100,32,"收货地址：",WHITE,WHITE,CYAN,LABEL,0}, //0
	    {205,460,230,32,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//21
	    {245,500,130,43,"提交",CYAN,LIGHTCYAN,WHITE,BUTTON,0}, //22
	    {390,500,130,43,"返回",CYAN,LIGHTCYAN,WHITE,BUTTON,0}, //23

	    
	}};
	strcpy(addOrderWin.controls[1].text, str);
	cleanBk();
	window_show(addOrderWin); 
	addOrderWin=window_run(addOrderWin);

	if(addOrderWin.current==22 ){
		if(addOrderWin.controls[3].text!='\0' && addOrderWin.controls[5].text!='\0' && addOrderWin.controls[7].text!='\0' && addOrderWin.controls[9].text!='\0' && 
		strlen(addOrderWin.controls[11].text)==4 || strlen(addOrderWin.controls[11].text)==6 && addOrderWin.controls[13].text!='\0' && addOrderWin.controls[15].text!='\0' && addOrderWin.controls[17].text!='\0' && 
		addOrderWin.controls[19].text!='\0' && addOrderWin.controls[21].text!='\0'){
			if(strlen(addOrderWin.controls[3].text)>=10 ){
				CONTROL_T miniWin={245,300,200,80,"用户名长度须小于10位",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
				control_show(miniWin) ;
				Sleep(1000); 
				return 110; 
			}else if(strlen(addOrderWin.controls[7].text)>=50 || strlen(addOrderWin.controls[19].text)>=50 || strlen(addOrderWin.controls[21].text)>=50){
				CONTROL_T miniWin={245,300,200,80,"地址名长度须小于50位",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
				control_show(miniWin) ;
				Sleep(1000); 
				return 110; 
				
			}else if(strlen(addOrderWin.controls[5].text)>=12){
				CONTROL_T miniWin={245,300,200,80,"电话号码长度过长",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
				control_show(miniWin) ;
				Sleep(1000); 
				return 110; 
				
			}else{
				OBJECT_T *p=(OBJECT_T *)malloc(sizeof(OBJECT_T));
				strcpy(p->ID,str);
				strcpy(p->name,addOrderWin.controls[3].text);
				strcpy(p->tele,addOrderWin.controls[5].text);
				strcpy(p->address,addOrderWin.controls[7].text);
				strcpy(p->object,addOrderWin.controls[9].text);
				//strcpy(p->type,addOrderWin.controls[11].text);
				if(strcmp(addOrderWin.controls[11].text,"普通")==0) p->type=1;
				else if (strcmp(addOrderWin.controls[11].text,"易碎")==0)  p->type=2;
				else if (strcmp(addOrderWin.controls[11].text,"冷链")==0)  p->type=3;
				else if (strcmp(addOrderWin.controls[11].text,"危险品")==0)  p->type=4;
				
				p->weight = atof(addOrderWin.controls[13].text);
				//sprintf(p->weight,"%g",addOrderWin.controls[13].text);
				//strcpy(p->weight,addOrderWin.controls[13].text);
				p->num = atoi(addOrderWin.controls[15].text);
				//strcpy(p->num,addOrderWin.controls[15].text);
				p->vol = atof(addOrderWin.controls[17].text);
				//strcpy(p->vol,addOrderWin.controls[17].text);
				strcpy(p->place_of_dispatch,addOrderWin.controls[19].text);
				strcpy(p->delivery_address,addOrderWin.controls[21].text);
				
				DateTime dt = getDateTime();
				sprintf(p->time, "%04d-%02d-%02d ",dt.year, dt.month, dt.day);
				
				p->state=1;
				
				
				insertAtTail(objectList,p);//添加节点
				//写入文件
				file_add(object_fp,sizeof(OBJECT_T),p) ;
				
				
				//弹窗 
				CONTROL_T miniWin={245,300,200,80,"创建成功",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
				control_show(miniWin) ;
				Sleep(1000); 
				return 110; 
			} 
			
		} 
		else{
			//弹窗 
				CONTROL_T miniWin={245,300,200,80,"数据不得为空",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
				control_show(miniWin) ;
				Sleep(1000); 
				return 110; 
		} 
	
	
	}else if(addOrderWin.current==23 ){
		if (p1->role==1) return 11; 
		if (p1->role==4) return 3; 
	}
		
	


}


//订单审核  112
int checkOrderWin(){
    WINDOW_T checkOrderWin={80,150,660,360,WHITE,5,{
        {90,160,100,50,"序号：",WHITE,WHITE,CYAN,LABEL,0},	//0
        {180,170,160,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,1},		//1
        
        {200,520,130,45,"审核通过",CYAN,LIGHTCYAN,WHITE,BUTTON,0},//2
        {360,520,130,45,"驳回",CYAN,LIGHTCYAN,WHITE,BUTTON,0},	//3
        {520,520,130,45,"返回",CYAN,LIGHTCYAN,WHITE,BUTTON,0},	//4
    }};

	cleanBk();
    window_show(checkOrderWin);
    
    
    static int pageNow=1;
    static int pageNum=1;
    static int pageCount=3;
    static int isSearch=0;
    LNode *tempList=initList();
    static char buffID[20]={0};
    static char buffName[20]={0};

    TABLE_T table={90,220,640,250,4,4,{"序号","客户姓名","联系电话","单号"}};
    char states[6][10]={"待审核","待出库","运输中","已送达","已驳回","待运输"};

   
    OBJECT_T *p;
    int count, start, i, j;
    
    for(int k=0;k<getListNodeCount(objectList);k++){
        p=(OBJECT_T *)findNode(objectList,k);
        if(p && p->state==1){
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
        sprintf(buf,"%d",start + i + 1);
        strcpy(table.data[i][j++], buf);
        strcpy(table.data[i][j++], p->name);
        strcpy(table.data[i][j++], p->tele);
        strcpy(table.data[i][j++], p->ID);
    }
										  
       
	
    table_show(table,pageNow,pageNum);
    checkOrderWin=window_run(checkOrderWin);

    if(checkOrderWin.current==2 || checkOrderWin.current==3){
        // 审核通过 / 驳回
        if(strlen(checkOrderWin.controls[1].text)==0){
            CONTROL_T miniWin={245,300,200,80,"请输入序号",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(1000);
            return 112;
        }

        int targetIndex=-1;
        OBJECT_T *target=NULL;
        int k = atoi(checkOrderWin.controls[1].text);
        target=(OBJECT_T *)findNode(tempList,k-1);
        if(target==NULL){
            CONTROL_T miniWin={245,300,200,80,"未找到待审核订单",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(1000);
            return 112;
        }
        
        for(int n=0;n<getListNodeCount(objectList);n++){
            p=(OBJECT_T *)findNode(objectList,n);
            if(p!=NULL && strcmp(p->ID, target->ID) == 0){
                target=p;
                targetIndex=n;
                break;
            }
        }
        
        
        
        

        if(checkOrderWin.current==2){
            target->state=2;
            file_update(object_fp, sizeof(OBJECT_T), target, targetIndex * sizeof(OBJECT_T));
            CONTROL_T miniWin={245,300,250,80,"审核通过，状态更新为待出库",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(1000);
            return 112;
        } else {
            WINDOW_T rejectWin={190,220,390,180,WHITE,4,{
                {200,260,100,40,"驳回原因：",WHITE,WHITE,CYAN,LABEL,0},
                {320,260,200,40,"",CYAN,LIGHTCYAN,WHITE,EDIT,1},
                {270,320,120,40,"确认",CYAN,LIGHTCYAN,WHITE,BUTTON,0},
                {430,320,120,40,"取消",CYAN,LIGHTCYAN,WHITE,BUTTON,0},
            }};
            cleanBk();
            window_show(rejectWin);
            rejectWin=window_run(rejectWin);
            if(rejectWin.current==2 && strlen(rejectWin.controls[1].text) > 0){
                target->state=5;
                strcpy(target->reject_reason, rejectWin.controls[1].text);
                file_update(object_fp, sizeof(OBJECT_T), target, targetIndex * sizeof(OBJECT_T));
                CONTROL_T miniWin={245,300,200,80,"订单已驳回",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
                control_show(miniWin);
                Sleep(1000);
            }
            return 112;
        }
    }
    else if(checkOrderWin.current==4){
        if (p1->role==1) return 11; 
		if (p1->role==4) return 3; 
    }
    else if(checkOrderWin.current==-1){
        if(pageNow>1){
            pageNow--;
        } else {
            CONTROL_T miniWin={245,300,200,80,"已是第一页",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(400);
            
        }
        
        return 112;
    }
    else if(checkOrderWin.current==-2){
        if(pageNow<pageNum){
            pageNow++;
        } else {
            CONTROL_T miniWin={245,300,200,80,"已是最后一页",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(400);
            
        }
        
        return 112;
    }

    return 112;
}

//查询订单界面  111
int selectOrderWin(){
    WINDOW_T selectOrderWin={80,150,660,360,WHITE,6,{
        {90,160,100,50,"订单号：",WHITE,WHITE,CYAN,LABEL,0}, //0
        {180,170,160,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,1},//1
        {360,160,100,50,"客户姓名：",WHITE,WHITE,CYAN,LABEL,0}, //2
        {460,170,100,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},//3
        {620,165,70,45,"查询",CYAN,LIGHTCYAN,WHITE,BUTTON,0},//4
        {321,525,130,45,"返回",CYAN,LIGHTCYAN,WHITE,BUTTON,0},//5
    }};

    cleanBk();
    window_show(selectOrderWin);

    static int pageNow=1;
    static int pageNum=1;
    static int pageCount=3;
    int count=0;
    int i,j;
    TABLE_T table={90,220,640,250,4,4,{"单号","客户姓名","联系电话","订单状态"}};
    char states[6][10]={"待审核","待出库","运输中","已送达","已驳回","待运输"};

    static LNode *tempList=initList();
    static char buff[20]={0};
    static int isSearch=0;   // 0=全部  1=条件查询
    int start;
    OBJECT_T *p;
    LNode *srcList;

    if(isSearch){
        srcList=tempList;
    }else{
        srcList=objectList;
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
        strcpy(table.data[i][j++],p->ID);
        strcpy(table.data[i][j++],p->name);
        strcpy(table.data[i][j++],p->tele);
        if(p->state>=1 && p->state<=6){
            strcpy(table.data[i][j++],states[p->state-1]);
        }else{
            strcpy(table.data[i][j++],"未知");
            printf("%d",p->state);
        }
        
    }

    table_show(table,pageNow,pageNum);
    selectOrderWin=window_run(selectOrderWin);

    if(selectOrderWin.current==4){
        if(strlen(selectOrderWin.controls[1].text)>0 ){
            strcpy(buff,selectOrderWin.controls[1].text);

            clearListKeepData(tempList);

            for(int k=0;k<getListNodeCount(objectList);k++){
                p=(OBJECT_T *)findNode(objectList,k);
                if(p!=NULL && strcmp(p->ID, buff) == 0){
                    insertAtTail(tempList,p);
                }
            }
            isSearch=1;
            pageNow=1;
        }
        else if(strlen(selectOrderWin.controls[3].text)>0 && strlen(selectOrderWin.controls[1].text)==0){
        	strcpy(buff,selectOrderWin.controls[3].text);

            clearListKeepData(tempList);

            for(int k=0;k<getListNodeCount(objectList);k++){
                p=(OBJECT_T *)findNode(objectList,k);
                if(p && strstr(p->name, buff)){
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
        return 111;
    }
    else if(selectOrderWin.current==-1){
        if(pageNow>1){
            pageNow--;
            return 111;
        }else{
            CONTROL_T miniWin={245,300,200,80,"已是第一页",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(400);
            return 111;
        }
    }
    else if(selectOrderWin.current==-2){
        if(pageNow<pageNum){
            pageNow++;
            return 111;
        }else{
            CONTROL_T miniWin={245,300,200,80,"已是最后一页",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(400);
            return 111;
        }
    }
    else if(selectOrderWin.current==5){
        if (p1->role==1) return 11; 
		if (p1->role==4) return 3; 
    }

    return 111;
}

//订单修改  113
int changeOrederWin(){
	
	OBJECT_T *p;
	char temp[32];
	char temp1[32];
	char temp2[32];
	WINDOW_T changeOrederWin={80,150,660,360,WHITE,4,{
        {90,160,100,50,"订单号：",WHITE,WHITE,CYAN,LABEL,0}, //0
        {180,170,160,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,1},//1
//        {360,160,100,50,"客户姓名：",WHITE,WHITE,CYAN,LABEL,0}, //2
//        {460,170,100,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,1},//3
        {620,165,70,45,"查询",CYAN,LIGHTCYAN,WHITE,BUTTON,0},//4
        {321,525,130,45,"返回",CYAN,LIGHTCYAN,WHITE,BUTTON,0},//5
    }};

    cleanBk();
    window_show(changeOrederWin);
    static int pageNow=1;
    static int pageNum=1;
    static int pageCount=3;
    static int isSearch=0;
    LNode *tempList=initList();
    static char buffID[20]={0};
    static char buffName[20]={0};

    TABLE_T table={90,220,640,250,4,4,{"序号","客户姓名","联系电话","单号"}};
    char states[6][10]={"待审核","待出库","运输中","已送达","已驳回","待运输"};

   
//    OBJECT_T *p;
    int count, start, i, j;
    
    for(int k=0;k<getListNodeCount(objectList);k++){
        p=(OBJECT_T *)findNode(objectList,k);
        if(p && p->state==1){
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
        sprintf(buf,"%d",start + i + 1);
        strcpy(table.data[i][j++], buf);
        strcpy(table.data[i][j++], p->name);
        strcpy(table.data[i][j++], p->tele);
        strcpy(table.data[i][j++], p->ID);
    }
										  
       
	
    table_show(table,pageNow,pageNum);
    
	changeOrederWin=window_run(changeOrederWin);
	if(changeOrederWin.current==2){
        if(strlen(changeOrederWin.controls[1].text)>0 ){

            OBJECT_T *target = NULL;
		    int found = 0;
		
		    for(int k=0; k<getListNodeCount(objectList); k++){
		        p = (OBJECT_T *)findNode(objectList, k);
		        if(p != NULL && strcmp(p->ID, changeOrederWin.controls[1].text) == 0){
		            target = p;
		            found = 1;
		            break;
		        }
		    }
		
		    if(found){
		        if(target->state == 1){
		            WINDOW_T addOrderWin={90,143,350,355,WHITE,24,{
				    {100,140,100,32,"订单号：",WHITE,WHITE,CYAN,LABEL,0}, //0
				    {205,140,230,32,"",WHITE,WHITE,CYAN,LABEL,0},
				    {100,172,100,32,"客户姓名：",WHITE,WHITE,CYAN,LABEL,0}, //0
				    {205,172,230,32,"",CYAN,LIGHTCYAN,WHITE,EDIT,1},			//3
				    {100,204,100,32,"联系电话：",WHITE,WHITE,CYAN,LABEL,0}, //0
				    {205,204,230,32,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//5
				    {100,236,100,32,"客户地址：",WHITE,WHITE,CYAN,LABEL,0}, //0
				    {205,236,230,32,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//7
				    {100,268,100,32,"货物名称：",WHITE,WHITE,CYAN,LABEL,0}, //0
				    {205,268,230,32,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//9
				    {100,300,100,32,"货物类型：",WHITE,WHITE,CYAN,LABEL,0}, //0
				    {205,300,230,32,"选择类型,普通,易碎,冷链,危险品",CYAN,LIGHTCYAN,WHITE,SLECT,0},
				    {100,332,100,32,"货物重量：",WHITE,WHITE,CYAN,LABEL,0}, //0
				    {205,332,230,32,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//13
				    {100,364,100,32,"货物数量：",WHITE,WHITE,CYAN,LABEL,0}, //0
				    {205,364,230,32,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//15
				    {100,396,100,32,"货物体积：",WHITE,WHITE,CYAN,LABEL,0}, //0
				    {205,396,230,32,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//17
				    {100,428,100,32,"发货地址：",WHITE,WHITE,CYAN,LABEL,0}, //0
				    {205,428,230,32,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//19
				    {100,460,100,32,"收货地址：",WHITE,WHITE,CYAN,LABEL,0}, //0
				    {205,460,230,32,"",CYAN,LIGHTCYAN,WHITE,EDIT,0},			//21
				    
				    {245,500,130,43,"修改",CYAN,LIGHTCYAN,WHITE,BUTTON,0}, //22
				    {390,500,130,43,"返回",CYAN,LIGHTCYAN,WHITE,BUTTON,0}, //23
				    
				    
				}};
				
				char state[5][20]={"","普通","易碎","冷链","危险品"};
				
				strcpy(addOrderWin.controls[1].text, target->ID);
				strcpy(addOrderWin.controls[3].text, target->name);
				strcpy(addOrderWin.controls[5].text, target->tele);
				strcpy(addOrderWin.controls[7].text, target->address);
				strcpy(addOrderWin.controls[9].text, target->object);
				//strcpy(addOrderWin.controls[11].text, state[target->type]);
				
				sprintf(temp, "%.2lf", target->weight);
				strcpy(addOrderWin.controls[13].text, temp);
				sprintf(temp1, "%d", target->num); 
				strcpy(addOrderWin.controls[15].text, temp1);
				sprintf(temp2, "%.2lf", target->vol);
				strcpy(addOrderWin.controls[17].text, temp2);
				
				strcpy(addOrderWin.controls[19].text, target->place_of_dispatch);
				strcpy(addOrderWin.controls[21].text, target->delivery_address);
				cleanBk();
				window_show(addOrderWin); 
				addOrderWin=window_run(addOrderWin);
			
				if(addOrderWin.current==22 ){
					if(addOrderWin.controls[3].text!='\0' && addOrderWin.controls[5].text!='\0' && addOrderWin.controls[7].text!='\0' && addOrderWin.controls[9].text!='\0' && 
					strlen(addOrderWin.controls[11].text)==4 && addOrderWin.controls[13].text!='\0' && addOrderWin.controls[15].text!='\0' && addOrderWin.controls[17].text!='\0' && 
					addOrderWin.controls[19].text!='\0' && addOrderWin.controls[21].text!='\0'){
						if(strlen(addOrderWin.controls[3].text)>=10 ){
							CONTROL_T miniWin={245,300,200,80,"用户名长度须小于10位",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
							control_show(miniWin) ;
							Sleep(1000); 
							return 113; 
						}else if(strlen(addOrderWin.controls[7].text)>=50 || strlen(addOrderWin.controls[19].text)>=50 || strlen(addOrderWin.controls[21].text)>=50){
							CONTROL_T miniWin={245,300,200,80,"地址名长度须小于50位",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
							control_show(miniWin) ;
							Sleep(1000); 
							return 113; 
							
						}else if(strlen(addOrderWin.controls[5].text)>=12){
							CONTROL_T miniWin={245,300,200,80,"电话号码长度过长",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
							control_show(miniWin) ;
							Sleep(1000); 
							return 113; 
							
						}else{
						
						
							strcpy(target->name,addOrderWin.controls[3].text);
							strcpy(target->tele,addOrderWin.controls[5].text);
							strcpy(target->address,addOrderWin.controls[7].text);
							strcpy(target->object,addOrderWin.controls[9].text);
							//strcpy(p->type,addOrderWin.controls[11].text);
							if(strcmp(addOrderWin.controls[5].text,"普通")==0) target->type=1;
							else if (strcmp(addOrderWin.controls[5].text,"易碎")==0)  target->type=2;
							else if (strcmp(addOrderWin.controls[5].text,"冷链")==0)  target->type=3;
							else if (strcmp(addOrderWin.controls[5].text,"危险品")==0)  target->type=4;
							
							target->weight = atof(addOrderWin.controls[13].text);
							//sprintf(p->weight,"%g",addOrderWin.controls[13].text);
							//strcpy(p->weight,addOrderWin.controls[13].text);
							target->num = atoi(addOrderWin.controls[15].text);
							//strcpy(p->num,addOrderWin.controls[15].text);
							target->vol = atof(addOrderWin.controls[17].text);
							//strcpy(p->vol,addOrderWin.controls[17].text);
							strcpy(target->place_of_dispatch,addOrderWin.controls[19].text);
							strcpy(target->delivery_address,addOrderWin.controls[21].text);
							
							//弹窗 
							CONTROL_T miniWin={245,300,200,80,"修改成功",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
							control_show(miniWin) ;
							Sleep(1000); 
							return 113; 
						} 
						
					} 
					else{
						//弹窗 
							CONTROL_T miniWin={245,300,200,80,"数据不得为空",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
							control_show(miniWin) ;
							Sleep(1000); 
							return 113; 
					} 
				
				
				}else if(addOrderWin.current==23 ){
					return 113; 
				}
		        } else {
		            CONTROL_T miniWin={245,300,200,80,"已审核，无法修改",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
		            control_show(miniWin);
		            Sleep(1000);
		            return 113;
		        }
		    } else {
		        CONTROL_T miniWin={245,300,200,80,"不存在该订单",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
		        control_show(miniWin);
		        Sleep(1000);
		        return 113;
		    }
			
			
			
			for(int k=0;k<getListNodeCount(objectList);k++){
                p=(OBJECT_T *)findNode(objectList,k);
                if(p!=NULL && strcmp(p->ID, changeOrederWin.controls[1].text) == 0 &&p->state==1){
                    
			}
			else if(p!=NULL && strcmp(p->ID, changeOrederWin.controls[1].text) == 0 &&p->state!=1){
				CONTROL_T miniWin={245,300,200,80,"已审核，无法修改",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
				control_show(miniWin) ;
				Sleep(1000); 
				return 113; 
			}
			else if(p==NULL || strcmp(p->ID, changeOrederWin.controls[1].text) != 0 ){
				CONTROL_T miniWin={245,300,200,80,"不存在该订单",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
				control_show(miniWin) ;
				Sleep(1000); 
				return 113; 
			}
			}
           
        }
	}
	if(changeOrederWin.current==3){
		if (p1->role==1) return 11; 
		if (p1->role==4) return 3; 
	}else if(changeOrederWin.current==-1){
        if(pageNow>1){
            pageNow--;
        } else {
            CONTROL_T miniWin={245,300,200,80,"已是第一页",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(400);
            
        }
        
        return 113;
    }
    else if(changeOrederWin.current==-2){
        if(pageNow<pageNum){
            pageNow++;
        } else {
            CONTROL_T miniWin={245,300,200,80,"已是最后一页",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
            control_show(miniWin);
            Sleep(400);
            
        }
        
        return 113;
    }
	
	
} 

//114 订单跟踪
int followOrderWin(){
	    WINDOW_T followOrderWin={80,150,660,360,WHITE,4,{
        {90,160,100,50,"订单号：",WHITE,WHITE,CYAN,LABEL,0}, //0
        {180,170,160,30,"",CYAN,LIGHTCYAN,WHITE,EDIT,1},//1
        {620,165,70,45,"查询",CYAN,LIGHTCYAN,WHITE,BUTTON,0},//2
        {321,525,130,45,"返回",CYAN,LIGHTCYAN,WHITE,BUTTON,0},//3
	    }};
	
	    cleanBk();
	    window_show(followOrderWin);
	
	    static int pageNow=1;
	    static int pageNum=1;
	    static int pageCount=3;
	    int count=0;
	    int i,j;
	    TABLE_T table={90,220,640,250,4,4,{"单号","客户姓名","联系电话","订单状态"}};
	    char states[6][10]={"待审核","待出库","运输中","已送达","已驳回","待运输"};
	
	    static LNode *tempList=initList();
	    static char buff[20]={0};
	    static int isSearch=0;   // 0=全部  1=条件查询
	    int start;
	    OBJECT_T *p;
	    LNode *srcList;
	
	    if(isSearch){
	        srcList=tempList;
	    }else{
	        srcList=objectList;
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
	        strcpy(table.data[i][j++],p->ID);
	        strcpy(table.data[i][j++],p->name);
	        strcpy(table.data[i][j++],p->tele);
	        if(p->state>=1 && p->state<=6){
	            strcpy(table.data[i][j++],states[p->state-1]);
	        }else{
	            strcpy(table.data[i][j++],"未知");
	        }
	        
	    }
	
	    table_show(table,pageNow,pageNum);
	    followOrderWin=window_run(followOrderWin);
	
	    if(followOrderWin.current==2){
	        if(strlen(followOrderWin.controls[1].text)>0 ){
	            strcpy(buff,followOrderWin.controls[1].text);
	
	            clearListKeepData(tempList);
	
	            for(int k=0;k<getListNodeCount(objectList);k++){
	                p=(OBJECT_T *)findNode(objectList,k);
	                if(p!=NULL && strcmp(p->ID, buff) == 0){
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
	        return 114;
	    }
	    else if(followOrderWin.current==-1){
	        if(pageNow>1){
	            pageNow--;
	            return 114;
	        }else{
	            CONTROL_T miniWin={245,300,200,80,"已是第一页",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
	            control_show(miniWin);
	            Sleep(400);
	            return 114;
	        }
	    }
	    else if(followOrderWin.current==-2){
	        if(pageNow<pageNum){
	            pageNow++;
	            return 114;
	        }else{
	            CONTROL_T miniWin={245,300,200,80,"已是最后一页",CYAN,LIGHTCYAN,WHITE,BUTTON,0};
	            control_show(miniWin);
	            Sleep(400);
	            return 114;
	        }
	    }
	    else if(followOrderWin.current==3){
	        if (p1->role==1) return 11; 
			if (p1->role==4) return 3; 
	    }
	
	    return 114;
		
	

	
} 
 


