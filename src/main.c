#include "FlightSystem.h"

int main()
{
    //为用户头节点 管理员头节点 航班头节点分配内存
    User *userhead = (User *)malloc(sizeof(User));
    Admin *adminhead = (Admin *)malloc(sizeof(Admin));
    Flight *flighthead = (Flight *)malloc(sizeof(Flight));

    if(userhead == NULL || adminhead == NULL || flighthead == NULL)
    {
        printf("内存分配失败！\n");
        return -1;
    }
    //为三个头节点赋值
    userhead->next = NULL;
    adminhead->next = NULL;
    flighthead->next = NULL;
    //调用菜单函数
    while(1){
    menu(userhead,adminhead,flighthead);
    }
    return 0;
}
