#include <graphics.h>		// 引用图形库头文件
#include <conio.h>
#include <stdio.h>
#include "Public/list.h"
#include "Public/file.h"
#include "View/control.h"
#include "app/startWin.h"
#include "app/loginWin.h"
#include "app/mainWin.h"
#include "app/data.h"
#include "app/mainWin/sysManage.h"

using namespace std;


////////////////////////////////////////////
LNode *userList=NULL;
FILE * user_fp=NULL;
USER_T *p1=NULL;

LNode *objectList=NULL;
FILE * object_fp=NULL;

LNode *serviceList=NULL;
FILE * service_fp=NULL;

LNode *orderreposeList=NULL;
FILE *orderrepose_fp=NULL;

int file_pos=0;
////////////////////////////////////////////


int main()
{
	//系统启动初始化
	//先打开文件
	user_fp=file_open("data/user.txt"); 
	object_fp=file_open("data/object.txt"); 
	service_fp=file_open("data/service.txt"); 
	orderrepose_fp=file_open("data/respose.txt"); 
	//读取文件初始化链表
	userList=user_data_init(user_fp);
	objectList=object_data_init(object_fp,objectList);
	serviceList=object_data_init(service_fp,serviceList);
	orderreposeList=object_data_init(orderrepose_fp,orderreposeList);
	
	initgraph(800, 600,EX_SHOWCONSOLE);	// 创建绘图窗口，

	
	IMAGE img;
	loadimage(&img,"img/bk002.png",800,600);	
	putimage(0,0, &img);
		
	int (*func[6])()={startWin,loginWin,mainWin,mainWin_4,mainWin_2,mainWin_3};//345
	int (*func_1[7])()={system_manage_Win,order_manage_Win,storeManageWin,tansmitManageWin,analyWin,serviceWin,chgePwdwin};
	int (*func_1_1[7])()={addUserWin,selectUserWin,recPwdwin};
	int (*func_1_2[7])()={addOrderWin,selectOrderWin,checkOrderWin,changeOrederWin,followOrderWin};
	int (*func_2_1[3])()={putin,putout,storemanage};
	int (*func_3_1[3])()={transfollow,updattrans};
	int (*func_4_1[4])()={questionWin,questionshowWin,orderrespose,followrespon};
	
	int win_id=0;
	
	while(1){
		if(win_id>=0 && win_id<=9) win_id=func[win_id]();
		else if(win_id>=10 && win_id<=27) {
			win_id-=10;
			win_id=func_1[win_id]();
		}else if(win_id>=100 && win_id<=107){
			win_id-=100;
			win_id=func_1_1[win_id]();
		}else if(win_id>=110 && win_id<=115){
			win_id-=110;
			win_id=func_1_2[win_id]();
		}else if(win_id>=210 && win_id<=213){
			win_id-=210;
			win_id=func_2_1[win_id]();
		}else if(win_id>=310 && win_id<=313){
			win_id-=310;
			win_id=func_3_1[win_id]();
		}else if(win_id>=410 && win_id<=413){
			win_id-=410;
			win_id=func_4_1[win_id]();
		}
		
		
	}
	

	
	_getch();				// 按任意键继续
	closegraph();			// 关闭绘图窗口
	return 0;
}
