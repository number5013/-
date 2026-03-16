#pragma once
#include<time.h>
struct card {
	char aname[18];
	char apwd[8];//密码
	int astatus;//上机状态
	time_t tstart;//开卡时间
	time_t tend;//卡的截止时间
	float ftu;//累计金额
	time_t tlast;//最后使用时间
	int nuc;//使用次数
	float bal;//余额
	int ndel;//删除状态机，0为未删除

};