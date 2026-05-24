#include "FlightSystem.h"

// 提前声明 Init_admin
static Admin *Init_admin(Admin *adminhead);

int adminLogin(Admin *adminhead,Admin **currentAdmin)
{
    Admin *p=Init_admin(adminhead);
    //定义临时变量
    char login_adminName[20];
    char login_pwd[20];
    int count = 0;
    while(count < 3){
        //进入判断逻辑
        //输入管理员名称
        printf("请输入管理员名称：");
        scanf("%19s",login_adminName);
        while(getchar() != '\n');

        //输入管理员密码
        printf("输入管理员密码：");
        scanf("%19s",login_pwd);
        while(getchar() != '\n');


        if((strcmp(p->adminName,login_adminName)==0) && (strcmp(p->pwd,login_pwd) == 0))
        {
            *currentAdmin = p;
            printf("❤️  管理员登录成功！❤️\n");
            return 1;
        }
        count++;
        printf("😢名称或密码错误！");
        if(3 - count > 0)
        {
            printf("还剩余 %d 次机会\n", 3 - count);
        }
    }
    printf("已输错3次,登录失败,退出登录！\n");
    return 0;   // 3次用完返回0，不进入功能菜单
}


// 初始化管理员（只执行一次）
static Admin *Init_admin(Admin *adminhead)
{
    Admin *admin = (Admin *)malloc(sizeof(Admin));
    if (admin == NULL) {
        printf("管理员节点创建失败！\n");
        return NULL;
    }

    // ✅ 字符串必须用 strcpy ！！！
    strcpy(admin->adminName, "mrzhao");
    strcpy(admin->pwd, "12345");
    strcpy(admin->airline,"南方航空");
    admin->next = NULL;

    // 尾插
    Admin *p = adminhead;
    while (p->next != NULL) {
        p = p->next;
    }
    p->next = admin;
    return admin;
}