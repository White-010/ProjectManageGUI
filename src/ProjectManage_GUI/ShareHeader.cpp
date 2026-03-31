#include "ShareHeader.h"

ConfigInfo g_ConfigInfo;
QMap<UserGender, QString> s_mapDescription_UserGender = { { Gender_UnKnow,"未知" },{ Gender_Man,"男性" },{ Gender_Woman,"女性" }};
QMap<TaskStatus, QString> s_mapDescription_TaskStatus = { { Task_UnKnow,"未知" },{ Task_WaitStart,"未开始" },{ Task_Runing,"进行中" },{ Task_Completion,"已完成" },{ Task_TimeOut,"已超时" },{ Task_Pause,"已暂停" },{ Task_Abandonment,"已作废" } };
QMap<TaskPriority, QString> s_mapDescription_TaskPriority = { { Lowest ,"最低" },{ Low ,"较低" },{ Medium ,"中等" },{ High ,"高优先级" },{ Critical ,"紧急" } };
QMap<ProjectInfoStatus, QString> s_mapDescription_ProjectStatus = { { Project_UnKnow ,"未知" },{ Project_Wait,"待启动" },{ Project_Runing ,"进行中" },{ Project_Completion ,"已完结" },{ Project_Pause ,"暂停中" },{ Project_Abandonment ,"已废弃" } };

int RGB2Int(int * rgb)
{
	return rgb[2] << 16 | rgb[1] << 8 | rgb[0];
}

void Int2RGB(int & nRGB, int * RGB)
{
	RGB[0] = (nRGB & 0x0000FF);
	RGB[1] = (nRGB & 0x00FF00) >> 8;
	RGB[2] = (nRGB & 0xFF0000) >> 16;
}