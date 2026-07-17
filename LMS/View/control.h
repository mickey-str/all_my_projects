#ifndef _CONTROL_H_
#define _CONTROL_H_

#define BUTTON		1
#define EDIT   		2
#define EDIT_PWD 	3
#define LABEL		4
#define SLECT  	5
#define SLECTED  	6

#define TEXT_HIGH 18
#define TEXT_WIDTH  (TEXT_HIGH*0.6) 

#define KEY_UP 		72
#define KEY_DOWN	80
#define KEY_LEFT	75
#define KEY_RIGHT	77


//定义控件结构体
typedef struct control_t{
	int x;
	int y;
	double width;
	double height;
	char text[100];
	COLORREF bgColor0;
	COLORREF bgColor1;
	COLORREF textColor;
	int type;
	int state;
}CONTROL_T; 

typedef struct window_t{
	int x;
	int y;
	double width;
	double height;
	COLORREF bgColor;
	int count ;
	CONTROL_T controls[25];
	int current;
}WINDOW_T;


typedef struct table_t{
	int x;
	int y;
	double width;
	double height;
	int row ; 		//行数 
	int col ;		//列数 
	char text [10][20];//表的首行 
	char data[5][10][20];//存储数据 
	int count;//实际数据的行数 
}TABLE_T;

//显示表格
void table_show(TABLE_T table,int pageNow,int pageNum); 






//控件显示
void control_show(CONTROL_T ctrl); 

//窗口显示 
void window_show(WINDOW_T win );
//窗口运行驱动
WINDOW_T window_run(WINDOW_T win) ;
#endif
