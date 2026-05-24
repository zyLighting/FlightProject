#include "FlightSystem.h"


//管理用户信息函数
void manageUsers(User *userhead)
{
    //判空
    if(userhead->next == NULL)
    {
        printf("当前系统中无用户信息！😂😂😂");
        return;
    }
    //创建临时变量
    int choice;

    printf("\n👥  ++========= 管理用户信息 =========++👥\n");
    printf("1.查看用户列表👤\n");
    printf("2.添加新用户🐒\n");
    printf("3.删除用户🫂（不是抱是掐）\n");
    printf("4.更新用户信息🧌\n");
    printf("5.返回");
    printf("\n👥++=====================================++👥\n");

    printf("请选择：");
    scanf("%d", &choice);
    while(getchar() != '\n');
    
  switch(choice) 
    {
        // ==================================
        // 1. 查看所有用户
        // ==================================
        case 1: {
            printf("\n======= 所有注册用户 =======\n");
            User *p = userhead->next;
            int count = 0;
            
            while(p != NULL) {
                count++;
                printf("%d. 用户名：%s\n", count, p->username);
                printf("    身份证：%s\n", p->id);
                printf("    年龄：%d\n", p->age);
                if(p->flightNo != 0){
                    printf("    预定航班：未预订✈️\n");
                }else{
                    printf("    预订航班：%s\n", p->flightNo);
                }
               
                printf("----------------------------------------\n");
                p = p->next;
            }
            printf("共 %d 个用户\n", count);
            break;
        }

        // ==================================
        // 2. 添加新用户（调用你已有的注册）
        // ==================================
        case 2: {
            printf("======= 管理员添加新用户 =======\n");
            userRegister(userhead); 
            break;
        }

        // ==================================
        // 3. 删除用户（按用户名删除）
        // ==================================
        case 3: {
            char username[20];  
            printf("请输入要删除的用户名：");
            scanf("%19s", username);
            while(getchar() != '\n');
            
            User *p = userhead;
            while(p->next != NULL) {
                if(strcmp(p->next->username, username) == 0) {
                    User *temp = p->next;
                    p->next = temp->next;
                    free(temp);
                    printf("✅ 用户【%s】删除成功！\n", username);
                    return;
                }
                p = p->next;
            }
            printf("❌ 未找到该用户！\n");
            break;
        }

        // ==================================
        // 4. 更新用户信息（完整实现）
        // ==================================
        case 4: {
            char username[20];
            printf("请输入要更新的用户名：");
            scanf("%19s", username);
            while(getchar() != '\n');

            User *p = userhead->next;
            while(p != NULL) {
                if(strcmp(p->username, username) == 0) {
                    int choice;
                    printf("开始更新用户【%s】信息：\n",p->username);
                    while(1){
                    printf("请选择你想修改的信息：\n");
                    printf("1.用户名\n2.密码\n3.身份证号\n4.年龄\n5.返回\n");
                    printf("======🐈🐈🐈🐈🐈🐈🐈🐈==========\n");
                    printf("请选择：");
                    while(scanf("%d", &choice) != 1 || (choice < 1 || choice > 5))
                    {
                        printf("输入错误！请重新选择！\n");
                        break;
                    }

                    switch(choice)
                    {
                        case 1:
                            printf("请输入新用户名：");
                            scanf("%19s",p->username);
                            while(getchar() != '\n');
                            break;
                        case 2:
                            printf("请输入新密码：");
                            scanf("%19s", p->pwd);
                            while(getchar() != '\n');
                            break;
                        case 3:
                            printf("请输入新身份证号：");
                            scanf("%19s", p->id);
                            while(getchar() != '\n');
                            break;
                        case 4:
                            printf("请输入新年龄：");
                            scanf("%d", &p->age);
                            while(getchar() != '\n');
                            break;
                        case 5:
                            printf("返回上一级菜单！\n");
                            return;
                        default:
                            printf("无效选择\n");
                            break;

                    }
                        printf("✅ 用户信息更新成功！\n");
                    }
                    p = p->next;
                }
            }
                printf("❌ 未找到该用户！\n");
                break;
            }

            // ==================================
            // 5. 返回
            // ==================================
            case 5:
                printf("返回管理员菜单～\n");
                break;

            default:
                printf("无效选择！\n");
                break;
        }
    
}