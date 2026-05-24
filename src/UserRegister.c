#include "FlightSystem.h"

// 用户注册（严格匹配你的结构体）
void userRegister(User *userhead)
{
    // 临时变量
    char reg_username[20];
    char reg_pwd[20];
    char reg_id[20];
    int reg_age;

    User *p = NULL;
    User *newUser = NULL;

    printf("\n++========= 用户注册 ===========++\n");

      // ======================
    // 用户名循环输入（直到不重复为止）
    // ======================
    while(1)
    {
        printf("请输入用户名：");
        scanf("%19s", reg_username);
        while(getchar() != '\n');

        // 检查是否重复
        int exists = 0;
        p = userhead->next;
        while(p != NULL)
        {
            if(strcmp(p->username, reg_username) == 0)
            {
                exists = 1;
                break;
            }
            p = p->next;
        }

        if(exists)
        {
            printf("❌ 用户名已存在！请换一个重新输入！\n");
        }
        else
        {
            // 不重复 → 退出循环，继续注册
            break;
        }
    }


    // 3. 输入密码
    printf("请输入密码：");
    scanf("%19s", reg_pwd);
    while (getchar() != '\n');

    // 4. 输入身份证号
    printf("请输入身份证号：");
    scanf("%19s", reg_id);
    while (getchar() != '\n');

    // 5. 输入年龄
    printf("请输入年龄：");
    scanf("%d", &reg_age);
    while (getchar() != '\n');

    // ==============================================
    // 6. 创建新用户节点
    // ==============================================
    newUser = (User *)malloc(sizeof(User));
    if (newUser == NULL)
    {
        printf("内存分配失败，注册失败！\n");
        return;
    }

    // 赋值（严格匹配你的结构体）
    strcpy(newUser->username, reg_username);
    strcpy(newUser->pwd, reg_pwd);
    strcpy(newUser->id, reg_id);
    newUser->age = reg_age;

    newUser->next = NULL;

    // ==============================================
    // 7. 尾插法插入链表
    // ==============================================
    p = userhead;
    while (p->next != NULL)
    {
        p = p->next;
    }
    p->next = newUser;

    printf("✅ 注册成功！请返回登录！\n");
    printf("++=========================++\n"); 
    return;
}