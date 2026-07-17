#ifndef _SYSMANAGE_H_
#define _SYSMANAGE_H_

#include "../chgePwd.h"
#include "orderManage.h"
#include "storeManage.h"
#include "tansmit.h"
#include "analy.h"
#include "service.h"

int system_manage_Win();

//创建用户界面 
int addUserWin();

//查询用户界面
int selectUserWin();

//密码重置 
int recPwdwin();
#endif
