#include "FlightSystem.h"

int userLogin(User *userhead,User **currentUser)
{   
    if(userhead->next == NULL)
    {
        printf("系统中无用户信息，请您注册！\n");
        userRegister(userhead);
        return 0;
    }
    char login_username[20];
    char login_pwd[20];
    int count=0;
    while(count < 3){
    printf("请输入您的用户名：");
    scanf("%19s",login_username);
    while(getchar()!='\n');
    printf("请输入您的密码:");
    scanf("%19s",login_pwd);
    while(getchar()!='\n');

   for(User *p = userhead->next;p != NULL;p=p->next){
        if((strcmp(p->username,login_username)==0) && (strcmp(p->pwd,login_pwd) == 0))
        {   
            *currentUser = p;
            printf("👌登录成功！\n");
            return 1;
        }
   }
    count++;
        printf("😢用户名或密码错误！");
        if(3 - count > 0)
        {
            printf("还剩余 %d 次机会\n", 3 - count);
        }
    }

    printf("已输错3次,登录失败,退出登录！\n");
    return 0;   // 3次用完返回0，不进入功能菜单
}