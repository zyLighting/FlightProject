#include "FlightSystem.h"

void menu(User *userhead,Admin *adminhead,Flight *flighthead)
{
    int choice;
    int adminflag = 0;
    printf("++========================================++\n");
    printf("+           🐂欢迎使用航班系统🐎             +\n");
    printf("++========================================++\n");
    printf("请选择您的身份：\n");
    printf("1.用户\n2.管理员\n3.退出本系统\n");
    printf("请选择：");

    //循环判断
    while(1){
    if(scanf("%d",&choice) != 1 || choice < 1 || choice > 3)
    {   while(getchar() != '\n');
        printf("输入错误！请输入1、2或3其中一个数字！\n");
       
    }
    else
    {
        break;
    }
    }

    switch(choice)
    {
        case 1:
            userMenu(userhead,flighthead);
            break;
        case 2:
            adminMenu(adminhead, flighthead,userhead);
            break;
        case 3:
            printf("感谢您使用本系统！\n");
            exit(0);
            break;
        default:
            printf("\n");
            break;
    }

}

void userMenu(User *userhead,Flight *flighthead){
    int choice;
    int flag = 0;  // 0=未登录, 1=登录成功
    User *currentUser = NULL;//保存当前登录的用户
    while(1)
    {
        // ========== 未登录状态：显示登录/注册菜单 ==========
        if(flag == 0)
        {
            printf("\n++========================================++\n");
            printf("欢迎您，用户！\n");
            printf("请您选择用户功能~\n");
            printf("1.用户登录\n2.用户注册\n3.返回上一级菜单\n");
            printf("++========================================++\n");
            printf("请选择：");
            
            // 循环判断输入
            while(1){
                if(scanf("%d",&choice) != 1 || choice < 1 || choice > 3)
                {   
                    while(getchar() != '\n');
                    printf("输入错误！请输入1、2或3其中一个数字！\n");
                }
                else
                {
                    break;
                }
            }
            
            switch(choice)
            {
                case 1:
                    flag = userLogin(userhead,&currentUser);  // 登录成功返回1，失败返回0
                    break;
                case 2:
                    userRegister(userhead);      // 注册完直接回到这个循环
                    // 注册成功后提示用户可以登录
                    break;
                case 3:
                    printf("返回身份选择界面！\n");
                    return;  // 返回主菜单
                default:
                    printf("系统发生错误,请重新启动！\n");
                    break;
            }
        }
        
        // ========== 登录成功状态：显示功能菜单 ==========
        else if(flag == 1)
        {
            printf("\n++===== 用户菜单 =====++\n");
            printf("1. 航班信息查询\n");
            printf("2. 航班预订\n");
            printf("3. 航班取消预订\n");
            printf("4. 退出登录\n");
            printf("++===================++\n");
            printf("请选择：");

            if (scanf("%d", &choice) != 1) {
                while(getchar() != '\n');
                printf("输入错误，请输入数字！\n");
                continue;
            }

            switch (choice) {
                case 1:
                    searchFlights(flighthead);
                    break;
                case 2:
                    userBookFlight(currentUser, flighthead);
                    break;
                case 3:
                    userCancelFlight(currentUser,flighthead);
                    break;
                case 4:
                    printf("已退出登录。\n");
                    flag = 0;  // 回到未登录状态，而不是return
                    break;
                default:
                    printf("输入无效，请重新选择。\n");
                    break;
            }
        }
    }
}


//管理员菜单
//管理员菜单
void adminMenu(Admin *adminhead, Flight *flighthead, User *userhead){
    int choice;
    int flag = 0;  // 0=未登录, 1=登录成功
    Admin *currentAdmin = NULL;  // 保存当前登录的管理员信息
    
    while(1)
    {
        // ========== 未登录状态 ==========
        if(flag == 0)
        {
            printf("\n++========================================++\n");
            printf("              管理员登录界面                \n");
            printf("++========================================++\n");
            printf("1. 管理员登录\n");
            printf("2. 返回上一级菜单\n");
            printf("请选择：");
            
            while(1) {
                if(scanf("%d", &choice) != 1 || choice < 1 || choice > 2) {
                    while(getchar() != '\n');
                    printf("输入错误！请输入1或2！\n");
                } else {
                    break;
                }
            }
            
            switch(choice) {
                case 1:
                    // 调用登录函数，传入currentAdmin的地址
                    flag = adminLogin(adminhead, &currentAdmin);
                    if(flag == 1) {
                        printf("✅ 登录成功！欢迎%s航司管理员 %s\n", currentAdmin->airline, currentAdmin->adminName);
                    } else {
                        printf("❌ 登录失败！\n");
                    }
                    break;
                case 2:
                    printf("返回身份选择界面！\n");
                    return;  // 返回主菜单
                default:
                    printf("\n");
                    break;
            }
        }
        
        // ========== 登录成功状态 ==========
        else if(flag == 1)
        {
            printf("\n❤️  ++===== 管理员功能菜单 =====++❤️\n");
            printf("当前航司：%s\n", currentAdmin->airline);
            printf("1. 航班信息录入\n");
            printf("2. 航班行程取消\n");
            printf("3. 航班信息更新\n");
            printf("4. 航班信息显示\n");
            printf("5. 用户信息管理\n");
            printf("6. 退出登录\n");
            printf("++========================++\n");
            printf("请选择：");

            if(scanf("%d", &choice) != 1) {
                while(getchar() != '\n');
                printf("输入错误，请输入数字！\n");
                continue;
            }
            while(getchar() != '\n');
            switch(choice) {
                case 1:
                    addFlight(currentAdmin, flighthead);  // 传入currentAdmin
                    break;
                case 2:
                    deleteFlight(currentAdmin, flighthead);  // 传入currentAdmin
                    break;
                case 3:
                    updateFlight(currentAdmin, flighthead);  // 传入currentAdmin
                    break;
                case 4:
                    displayAllFlights(currentAdmin, flighthead);  // 传入currentAdmin
                    break;
                case 5:
                    manageUsers(userhead); 
                    break;
                case 6:
                    printf("已退出登录。\n");
                    flag = 0;
                    currentAdmin = NULL;  // 清空管理员信息
                    break;
                default:
                    printf("输入无效，请重新选择。\n");
                    break;
            }
        }
    }
}