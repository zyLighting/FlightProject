#ifndef __FLIGHTSYSTEM_H
#define __FLIGHTSYSTEM_H

//嵌套头文件
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

//结构体定义

//用户结构体
typedef struct User
{
    char id[20];//身份证号
    char username[20];//用户名
    char pwd[20];//密码
    int age;//年龄
    char flightNo[20];//预定的航班号
    int seatType;//座位类型
    struct User *next;//指针域
}User;

//航班结构体
typedef struct Flight
{
    char flightNo[20];//航班号
    char airline[20];//所属航司
    char start[20];//出发地
    char end[20];//目的地
    char startTime[20];//出发时间
    int seat[3];//座位数 0为经济舱座位数 1为商务舱座位数 2为头等舱座位数
    int flightPrice[3];//机票价格 0为经济舱价格 1为商务舱价格 2为头等舱价格
    float paylow;//手续费
    int oilPrice;//燃油费
    int buildPrice;//机建费
    struct Flight *next;//指针域

}Flight;

//管理员结构体
typedef struct Admin
{
    char adminName[20];   // 管理员账号
    char pwd[20];          // 密码
    char airline[20];   //所属航司
    struct Admin *next;
} Admin;

//函数声明

//菜单函数
void menu(User *userhead,Admin *adminhead,Flight *flighthead);//菜单函数
void userMenu(User *userhead,Flight *flighthead);//用户身份菜单
void adminMenu(Admin *adminhead,Flight *flighthead,User *userhead);//管理员菜单

//用户功能函数
int userLogin(User *userhead,User **currentUser);//用户登录
void userRegister(User *userhead);//用户注册
void userBookFlight(User *currentUser, Flight *flighthead);//用户预定航班函数
void userCancelFlight(User *currentUser,Flight *flighthead);//用户退票

//管理员功能函数
int adminLogin(Admin *adminhead,Admin **currentAdmin);//管理员登录
void addFlight(Admin *currentAdmin, Flight *flighthead);//添加新航班函数
void deleteFlight(Admin *currentAdmin, Flight *flighthead);//删除航班函数
void updateFlight(Admin *currentAdmin, Flight *flighthead);//更新航班信息函数
void displayAllFlights(Admin *currentAdmin,Flight *flighthead);//显示航班信息函数
void manageUsers(User *userhead);//管理用户信息函数

// 航班搜索功能
void searchFlights(Flight *flighthead);



#endif