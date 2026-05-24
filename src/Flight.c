#include "FlightSystem.h"
//添加新航班函数
void addFlight(Admin *currentAdmin, Flight *flighthead)
{   
    //设置工作指针
    Flight *p = flighthead->next;
    //为新航班节点分配内存空间
    Flight *newFlight = (Flight *)malloc(sizeof(Flight));
    if(newFlight == NULL)
    {
        printf("内存分配失败！\n");
        return;
    }
    printf("\n✈️  ++========= 航班信息录入 =========++✈️\n");
    //为新节点赋值
    printf("请输入航班号:");
    scanf("%19s",newFlight->flightNo);
    while(getchar() != '\n');
    //判断航班号是否存在

    p = flighthead->next;
    while(p!=NULL)
    {
         if(strcmp(p->flightNo, newFlight->flightNo) == 0) {
            printf("❌ 航班号 %s 已存在！\n", newFlight->flightNo);
            free(newFlight);
            return;
        }
        p = p->next;
    }

    //直接把当前管理员所属航司赋值给新建航班节点
    strcpy(newFlight->airline,currentAdmin->airline);

    printf("🛫请输入出发地:");
    scanf("%19s",newFlight->start);
    while(getchar() != '\n');

    printf("请输入目的地🛬:");
    scanf("%19s",newFlight->end);
    while(getchar() != '\n');

    // 输入出发时间
    printf("请输入出发时间(格式: YYYY-MM-DD HH:MM)🕧:");
    scanf("%19s", newFlight->startTime);
    while(getchar() != '\n');

     // 输入各舱位座位数
    printf("请输入经济舱座位数：");
    scanf("%d", &newFlight->seat[0]);
    while(getchar() != '\n');
    
    printf("请输入商务舱座位数：");
    scanf("%d", &newFlight->seat[1]);
    while(getchar() != '\n');
    
    printf("请输入头等舱座位数：");
    scanf("%d", &newFlight->seat[2]);
    while(getchar() != '\n');
    
    // 输入各舱位价格
    printf("请输入经济舱票价：");
    scanf("%d", &newFlight->flightPrice[0]);
    while(getchar() != '\n');
    
    printf("请输入商务舱票价：");
    scanf("%d", &newFlight->flightPrice[1]);
    while(getchar() != '\n');
    
    printf("请输入头等舱票价：");
    scanf("%d", &newFlight->flightPrice[2]);
    while(getchar() != '\n');
    
    // 输入燃油费
    printf("请输入燃油费：");
    scanf("%d", &newFlight->oilPrice);
    while(getchar() != '\n');
    
    // 输入机建费
    printf("请输入机建费：");
    scanf("%d", &newFlight->buildPrice);
    while(getchar() != '\n');
    
    // 输入手续费（退票时的手续费比例或金额）
    printf("请输入退票手续费的占比：");
    scanf("%f", &newFlight->paylow);
    while(getchar() != '\n');

    // 显示确认信息
    printf("\n👽++========= 航班信息确认 =========++👽\n");
    printf("航班号：%s\n", newFlight->flightNo);
    printf("所属航司：%s\n", newFlight->airline);
    printf("出发地：%s\n", newFlight->start);
    printf("目的地：%s\n", newFlight->end);
    printf("出发时间：%s\n", newFlight->startTime);
    printf("经济舱：%d座，¥%d\n", newFlight->seat[0], newFlight->flightPrice[0]);
    printf("商务舱：%d座，¥%d\n", newFlight->seat[1], newFlight->flightPrice[1]);
    printf("头等舱：%d座，¥%d\n", newFlight->seat[2], newFlight->flightPrice[2]);
    printf("燃油费：¥%d\n", newFlight->oilPrice);
    printf("机建费：¥%d\n", newFlight->buildPrice);
    printf("退票手续费：¥%.2f\n", newFlight->paylow);
    
    printf("\n确认添加该航班？(1-确认/0-取消)：");
    int confirm;
    scanf("%d", &confirm);
    while(getchar() != '\n');
    
    if(confirm == 1) {
        // 尾插法添加到航班链表
        p = flighthead;
        while(p->next != NULL) {
            p = p->next;
        }
        p->next = newFlight;
        newFlight->next = NULL;
        
        printf("✅ 航班 %s 添加成功！\n", newFlight->flightNo);
    } else {
        printf("已取消添加航班。\n");
        free(newFlight);
    }
    
    printf("++============================++\n");

}


//删除航班函数
void deleteFlight(Admin *currentAdmin, Flight *flighthead)
{   
    //判断航班链表是否为空
    if(flighthead->next == NULL)
    {
        printf("现在系统内并无航班！无需删除\n");
        return;
    }
    //设置临时变量
    char flightNo[20];
    //设置工作指针
    Flight *p = flighthead->next;
    Flight *prev = flighthead;

    printf("\n😭  ++========= 航班行程取消 =========++😭\n");
    printf("请输入想取消的航班号：");
    scanf("%19s",flightNo);
    while(getchar() != '\n');

    //检查该管理员是否有权限删除该航班号
    while(p!=NULL)
    {
        if(strcmp(p->flightNo,flightNo)==0){
            if(strcmp(p->airline,currentAdmin->airline)!=0)
            {
                printf("您正在尝试删除其他航司的航班！😡\n");
                printf("❌拒绝执行您的要求❌\n");
                return;
            }
            printf("已经成功找到您想删除的航班号！😍\n");
            printf("航班的基本信息为：\n");
            printf("航班号：%s\n", p->flightNo);
            printf("航线：%s → %s\n", p->start, p->end);
            printf("出发时间：%s\n", p->startTime);

            printf("\n确认删除❓(1-确认/0-取消)：");
            int confirm;
            scanf("%d", &confirm);
            while(getchar() != '\n');
            
            if(confirm == 1) {
                prev->next = p->next;
                free(p);
                printf("✅ 航班 %s 删除成功！\n", flightNo);
            } else {
                printf("已取消删除操作。\n");
            }
            return;
        }
        prev = p;
        p = p->next;
    }
    printf("未找到航班号！🤣🤣\n");
     
}

//更新航班信息函数
void updateFlight(Admin *currentAdmin, Flight *flighthead)
{
    //判空
    if(flighthead->next == NULL)
    {
        printf("当前系统中不存在航班信息！😭\n");
        return;
    }

    //设置临时变量
    char flightNo[20];

    //设置工作指针
    Flight *p = flighthead->next;

    //开始查找对应节点
    printf("\n🤔  ++========= 航班信息修改 =========++🤔\n");
    printf("请您输入您想修改的航班对应的航班号:");
    scanf("%19s",flightNo);
    while(getchar() != '\n');

    //开始遍历
    while(p != NULL)
    {
        if(strcmp(p->flightNo,flightNo)==0)
        {
            //检验当前管理员是否有权限修改对应航班信息
            if(strcmp(p->airline,currentAdmin->airline)!=0)
            {
                printf("您正在尝试修改其他航司的航班！😡\n");
                printf("❌拒绝执行您的要求❌\n");
                return;
            }
            printf("已经找到您想修改的航班！🥰🥰🥰\n");
            printf("\n当前航班信息:\n");
            printf("1. 航班号：%s\n", p->flightNo);
            printf("2. 出发地：%s\n", p->start);
            printf("3. 目的地：%s\n", p->end);
            printf("4. 出发时间：%s\n", p->startTime);
            printf("5. 经济舱：%d座，¥%d\n", p->seat[0], p->flightPrice[0]);
            printf("6. 商务舱：%d座，¥%d\n", p->seat[1], p->flightPrice[1]);
            printf("7. 头等舱：%d座，¥%d\n", p->seat[2], p->flightPrice[2]);
            printf("8. 燃油费：¥%d\n", p->oilPrice);
            printf("9. 机建费：¥%d\n", p->buildPrice);
            printf("10. 手续费占比：%.2f\n", p->paylow);

        while(1){
            printf("\n请选择要修改的项目（1-10，0-退出）：");
            int choice;
            scanf("%d", &choice);
            while(getchar() != '\n');
            
                switch(choice) {
                    case 1:
                        printf("请输入新航班号：");
                        scanf("%19s", p->flightNo);
                        while(getchar() != '\n');
                        break;
                    case 2:
                        printf("请输入新出发地：");
                        scanf("%19s", p->start);
                        while(getchar() != '\n');
                        break;
                    case 3:
                        printf("请输入新目的地：");
                        scanf("%19s", p->end);
                        while(getchar() != '\n');
                        break;
                    case 4:
                        printf("请输入新出发时间：");
                        scanf("%19s", p->startTime);
                        while(getchar() != '\n');
                        break;
                    case 5:
                        printf("请输入新经济舱座位数：");
                        scanf("%d", &p->seat[0]);
                        while(getchar() != '\n');
                        printf("请输入新经济舱票价：");
                        scanf("%d", &p->flightPrice[0]);
                        while(getchar() != '\n');
                        break;
                    case 6:
                        printf("请输入新商务舱座位数：");
                        scanf("%d", &p->seat[1]);
                        while(getchar() != '\n');
                        printf("请输入新商务舱票价：");
                        scanf("%d", &p->flightPrice[1]);
                        while(getchar() != '\n');
                        break;
                    case 7:
                        printf("请输入新头等舱座位数：");
                        scanf("%d", &p->seat[2]);
                        while(getchar() != '\n');
                        printf("请输入新头等舱票价：");
                        scanf("%d", &p->flightPrice[2]);
                        while(getchar() != '\n');
                        break;
                    case 8:
                        printf("请输入新燃油费：");
                        scanf("%d", &p->oilPrice);
                        while(getchar() != '\n');
                        break;
                    case 9:
                        printf("请输入新机建费：");
                        scanf("%d", &p->buildPrice);
                        while(getchar() != '\n');
                        break;
                    case 10:
                        printf("请输入新手续费占比：");
                        scanf("%f", &p->paylow);
                        while(getchar() != '\n');
                        break;
                    case 0:
                        printf("退出更新。\n");
                        return;
                    default:
                        printf("无效选择！\n");
                        break;
                }
                printf("✅航班信息更新成功！\n");
            }
            
        }
        p=p->next;
    }
    
    printf("未找到航班号！🤣🤣\n");

}

//显示航班信息函数
void displayAllFlights(Admin *currentAdmin,Flight *flighthead)
{
    printf("\n📋  ++========= %s航班列表 =========++📋\n", currentAdmin->airline);
    
    if(flighthead->next == NULL) {
        printf("暂无任何航班信息！\n");
        printf("++====================================++\n");
        return;
    }
    
    Flight *p = flighthead->next;
    int count = 0;
    
    while(p != NULL) {
        // 只显示当前航司的航班
        if(strcmp(p->airline, currentAdmin->airline) == 0) {
            count++;
            printf("\n航班 %d:\n", count);
            printf("  ✈️  航班号：%s\n", p->flightNo);
            printf("  🛫 出发地：%s\n", p->start);
            printf("  🛬 目的地：%s\n", p->end);
            printf("  🕐 出发时间：%s\n", p->startTime);
            printf("  💺 经济舱：%d座 | ¥%d/座\n", p->seat[0], p->flightPrice[0]);
            printf("  💺 商务舱：%d座 | ¥%d/座\n", p->seat[1], p->flightPrice[1]);
            printf("  👑 头等舱：%d座 | ¥%d/座\n", p->seat[2], p->flightPrice[2]);
            printf("  ⛽ 燃油费：¥%d\n", p->oilPrice);
            printf("  🏗️ 机建费：¥%d\n", p->buildPrice);
            printf("  💰 退票手续费：%.2f\n", p->paylow);
            printf("----------------------------------------\n");
        }
        p = p->next;
    }
    
    if(count == 0) {
        printf("暂无 %s 航司的航班信息。\n", currentAdmin->airline);
    } else {
        printf("\n共 %d 个航班\n", count);
    }
    
    printf("++====================================++\n");
}

//航班搜索功能函数  包含模糊查询为了让用户能够更好的选择自己需求的航班，
// 在用户进行航班搜索时，输入航班的价格或者起飞时间，到达时间时，
// 在内部搜索时把输入的价格换成价格段，时间换成时间段，最终查找到的是指定价格/时间前后的一段信息。
//同时也提供精确查询的功能，用户输入完整的航班号或者出发地目的地等信息时，能够精准的查找到对应的航班信息。
void searchFlights(Flight *flighthead)
{
    if(flighthead->next == NULL) {
        printf("当前系统中没有航班信息！\n");
        return;
    }
 
    printf("\n🔍  ++========= 航班搜索 =========++🔍\n");
    printf("请选择搜索方式：\n");
    printf("1. 精确查询（航班号/出发地/目的地）\n");
    printf("2. 模糊查询（价格段/时间段）\n");
    printf("请输入选择：");
    
    int choice;
    scanf("%d", &choice);
    while(getchar() != '\n');
 
    Flight *p = flighthead->next;
    int count = 0;
 
    if(choice == 1) {
        // 精确查询
        printf("\n请选择精确查询类型：\n");
        printf("1. 按航班号查询\n");
        printf("2. 按出发地查询\n");
        printf("3. 按目的地查询\n");
        printf("4. 按出发地+目的地查询\n");
        printf("请输入选择：");
        
        int subChoice;
        scanf("%d", &subChoice);
        while(getchar() != '\n');
 
        char keyword1[20], keyword2[20];
 
        switch(subChoice) {
            case 1:
                printf("请输入航班号：");
                scanf("%19s", keyword1);
                while(getchar() != '\n');
                printf("\n📋 搜索结果：\n");
                while(p != NULL) {
                    if(strcmp(p->flightNo, keyword1) == 0) {
                        count++;
                        printf("\n航班 %d:\n", count);
                        printf("  ✈️  航班号：%s\n", p->flightNo);
                        printf("  🏢 航司：%s\n", p->airline);
                        printf("  🛫 出发地：%s\n", p->start);
                        printf("  🛬 目的地：%s\n", p->end);
                        printf("  🕐 出发时间：%s\n", p->startTime);
                        printf("  💺 经济舱：%d座 | ¥%d/座\n", p->seat[0], p->flightPrice[0]);
                        printf("  💺 商务舱：%d座 | ¥%d/座\n", p->seat[1], p->flightPrice[1]);
                        printf("  👑 头等舱：%d座 | ¥%d/座\n", p->seat[2], p->flightPrice[2]);
                        printf("  ⛽ 燃油费：¥%d\n", p->oilPrice);
                        printf("  🏗️ 机建费：¥%d\n", p->buildPrice);
                        printf("----------------------------------------\n");
                    }
                    p = p->next;
                }
                break;
 
            case 2:
                printf("请输入出发地：");
                scanf("%19s", keyword1);
                while(getchar() != '\n');
                printf("\n📋 搜索结果：\n");
                while(p != NULL) {
                    if(strcmp(p->start, keyword1) == 0) {
                        count++;
                        printf("\n航班 %d:\n", count);
                        printf("  ✈️  航班号：%s\n", p->flightNo);
                        printf("  🏢 航司：%s\n", p->airline);
                        printf("  🛫 出发地：%s\n", p->start);
                        printf("  🛬 目的地：%s\n", p->end);
                        printf("  🕐 出发时间：%s\n", p->startTime);
                        printf("  💺 经济舱：%d座 | ¥%d/座\n", p->seat[0], p->flightPrice[0]);
                        printf("  💺 商务舱：%d座 | ¥%d/座\n", p->seat[1], p->flightPrice[1]);
                        printf("  👑 头等舱：%d座 | ¥%d/座\n", p->seat[2], p->flightPrice[2]);
                        printf("  ⛽ 燃油费：¥%d\n", p->oilPrice);
                        printf("  🏗️ 机建费：¥%d\n", p->buildPrice);
                        printf("----------------------------------------\n");
                    }
                    p = p->next;
                }
                break;
 
            case 3:
                printf("请输入目的地：");
                scanf("%19s", keyword1);
                while(getchar() != '\n');
                printf("\n📋 搜索结果：\n");
                while(p != NULL) {
                    if(strcmp(p->end, keyword1) == 0) {
                        count++;
                        printf("\n航班 %d:\n", count);
                        printf("  ✈️  航班号：%s\n", p->flightNo);
                        printf("  🏢 航司：%s\n", p->airline);
                        printf("  🛫 出发地：%s\n", p->start);
                        printf("  🛬 目的地：%s\n", p->end);
                        printf("  🕐 出发时间：%s\n", p->startTime);
                        printf("  💺 经济舱：%d座 | ¥%d/座\n", p->seat[0], p->flightPrice[0]);
                        printf("  💺 商务舱：%d座 | ¥%d/座\n", p->seat[1], p->flightPrice[1]);
                        printf("  👑 头等舱：%d座 | ¥%d/座\n", p->seat[2], p->flightPrice[2]);
                        printf("  ⛽ 燃油费：¥%d\n", p->oilPrice);
                        printf("  🏗️ 机建费：¥%d\n", p->buildPrice);
                        printf("----------------------------------------\n");
                    }
                    p = p->next;
                }
                break;
 
            case 4:
                printf("请输入出发地：");
                scanf("%19s", keyword1);
                while(getchar() != '\n');
                printf("请输入目的地：");
                scanf("%19s", keyword2);
                while(getchar() != '\n');
                printf("\n📋 搜索结果：\n");
                while(p != NULL) {
                    if(strcmp(p->start, keyword1) == 0 && strcmp(p->end, keyword2) == 0) {
                        count++;
                        printf("\n航班 %d:\n", count);
                        printf("  ✈️  航班号：%s\n", p->flightNo);
                        printf("  🏢 航司：%s\n", p->airline);
                        printf("  🛫 出发地：%s\n", p->start);
                        printf("  🛬 目的地：%s\n", p->end);
                        printf("  🕐 出发时间：%s\n", p->startTime);
                        printf("  💺 经济舱：%d座 | ¥%d/座\n", p->seat[0], p->flightPrice[0]);
                        printf("  💺 商务舱：%d座 | ¥%d/座\n", p->seat[1], p->flightPrice[1]);
                        printf("  👑 头等舱：%d座 | ¥%d/座\n", p->seat[2], p->flightPrice[2]);
                        printf("  ⛽ 燃油费：¥%d\n", p->oilPrice);
                        printf("  🏗️ 机建费：¥%d\n", p->buildPrice);
                        printf("----------------------------------------\n");
                    }
                    p = p->next;
                }
                break;
 
            default:
                printf("无效选择！\n");
                return;
        }
 
    } else if(choice == 2) {
        // 模糊查询（价格段/时间段）
        printf("\n请选择模糊查询类型：\n");
        printf("1. 按价格段查询\n");
        printf("2. 按时间段查询\n");
        printf("请输入选择：");
        
        int subChoice;
        scanf("%d", &subChoice);
        while(getchar() != '\n');
 
        if(subChoice == 1) {
            // 价格段查询
            int minPrice, maxPrice;
            printf("请输入最低价格：");
            scanf("%d", &minPrice);
            while(getchar() != '\n');
            printf("请输入最高价格：");
            scanf("%d", &maxPrice);
            while(getchar() != '\n');
 
            // 价格段：设置为输入价格的前后20%范围
            int priceRangeMin = minPrice * 0.8;
            int priceRangeMax = maxPrice * 1.2;
 
            printf("\n📋 搜索结果（价格范围：¥%d - ¥%d）：\n", priceRangeMin, priceRangeMax);
            while(p != NULL) {
                // 检查是否有任一舱位价格在价格段内
                int match = 0;
                for(int i = 0; i < 3; i++) {
                    if(p->flightPrice[i] >= priceRangeMin && p->flightPrice[i] <= priceRangeMax) {
                        match = 1;
                        break;
                    }
                }
                if(match) {
                    count++;
                    printf("\n航班 %d:\n", count);
                    printf("  ✈️  航班号：%s\n", p->flightNo);
                    printf("  🏢 航司：%s\n", p->airline);
                    printf("  🛫 出发地：%s\n", p->start);
                    printf("  🛬 目的地：%s\n", p->end);
                    printf("  🕐 出发时间：%s\n", p->startTime);
                    printf("  💺 经济舱：%d座 | ¥%d/座\n", p->seat[0], p->flightPrice[0]);
                    printf("  💺 商务舱：%d座 | ¥%d/座\n", p->seat[1], p->flightPrice[1]);
                    printf("  👑 头等舱：%d座 | ¥%d/座\n", p->seat[2], p->flightPrice[2]);
                    printf("  ⛽ 燃油费：¥%d\n", p->oilPrice);
                    printf("  🏗️ 机建费：¥%d\n", p->buildPrice);
                    printf("----------------------------------------\n");
                }
                p = p->next;
            }
 
        } else if(subChoice == 2) {
            // 时间段查询
            char startTime[20], endTime[20];
            printf("请输入起始时间（格式: YYYY-MM-DD HH:MM）：");
            scanf("%19s", startTime);
            while(getchar() != '\n');
            printf("请输入结束时间（格式: YYYY-MM-DD HH:MM）：");
            scanf("%19s", endTime);
            while(getchar() != '\n');
 
            printf("\n📋 搜索结果（时间范围：%s - %s）：\n", startTime, endTime);
            while(p != NULL) {
                // 简单的字符串比较（假设时间格式正确）
                if(strcmp(p->startTime, startTime) >= 0 && strcmp(p->startTime, endTime) <= 0) {
                    count++;
                    printf("\n航班 %d:\n", count);
                    printf("  ✈️  航班号：%s\n", p->flightNo);
                    printf("  🏢 航司：%s\n", p->airline);
                    printf("  🛫 出发地：%s\n", p->start);
                    printf("  🛬 目的地：%s\n", p->end);
                    printf("  🕐 出发时间：%s\n", p->startTime);
                    printf("  💺 经济舱：%d座 | ¥%d/座\n", p->seat[0], p->flightPrice[0]);
                    printf("  💺 商务舱：%d座 | ¥%d/座\n", p->seat[1], p->flightPrice[1]);
                    printf("  👑 头等舱：%d座 | ¥%d/座\n", p->seat[2], p->flightPrice[2]);
                    printf("  ⛽ 燃油费：¥%d\n", p->oilPrice);
                    printf("  🏗️ 机建费：¥%d\n", p->buildPrice);
                    printf("----------------------------------------\n");
                }
                p = p->next;
            }
 
        } else {
            printf("无效选择！\n");
            return;
        }
 
    } else {
        printf("无效选择！\n");
        return;
    }
 
    if(count == 0) {
        printf("\n未找到符合条件的航班！\n");
    } else {
        printf("\n共找到 %d 个航班\n", count);
    }
    printf("++====================================++\n");
}


//用户预定航班函数
void userBookFlight(User *currentUser, Flight *flighthead)
{
    //判断航班链表是否为空
    if(flighthead->next == NULL)
    {
        printf("目前没有可用的航班信息！🐒\n");
        return;
    }

      // 检查用户是否已有预订
    if(strlen(currentUser->flightNo) > 0) {
        printf("您已经预订了航班 %s，无法再次预订！\n", currentUser->flightNo);
        return;
    }
    printf("\n🎫  ++========= 航班预订 =========++🎫\n");
    printf("请输入要预订的航班号：");
    char flightNo[20];
    scanf("%19s", flightNo);
    while(getchar() != '\n');
 
    Flight *p = flighthead->next;
    while(p != NULL) {
        if(strcmp(p->flightNo, flightNo) == 0) {
            // 找到航班，显示信息
            printf("\n找到航班信息：\n");
            printf("  ✈️  航班号：%s\n", p->flightNo);
            printf("  🏢 航司：%s\n", p->airline);
            printf("  🛫 出发地：%s\n", p->start);
            printf("  🛬 目的地：%s\n", p->end);
            printf("  🕐 出发时间：%s\n", p->startTime);
            printf("  💺 经济舱：%d座 | ¥%d/座\n", p->seat[0], p->flightPrice[0]);
            printf("  💺 商务舱：%d座 | ¥%d/座\n", p->seat[1], p->flightPrice[1]);
            printf("  👑 头等舱：%d座 | ¥%d/座\n", p->seat[2], p->flightPrice[2]);
            printf("  ⛽ 燃油费：¥%d\n", p->oilPrice);
            printf("  🏗️ 机建费：¥%d\n", p->buildPrice);
 
            // 选择舱位
            printf("\n请选择舱位：\n");
            printf("1. 经济舱\n");
            printf("2. 商务舱\n");
            printf("3. 头等舱\n");
            printf("请输入选择：");
            
            int seatChoice;
            scanf("%d", &seatChoice);
            while(getchar() != '\n');
 
            if(seatChoice < 1 || seatChoice > 3) {
                printf("无效选择！\n");
                return;
            }
 
            int seatType = seatChoice - 1;
            if(p->seat[seatType] <= 0) {
                printf("该舱位已售罄！\n");
                return;
            }
 
            // 计算总价
            int totalPrice = p->flightPrice[seatType] + p->oilPrice + p->buildPrice;
 
            printf("\n预订确认：\n");
            printf("  用户：%s\n", currentUser->username);
            printf("  航班：%s\n", p->flightNo);
            printf("  舱位：%s\n", seatType == 0 ? "经济舱" : (seatType == 1 ? "商务舱" : "头等舱"));
            printf("  票价：¥%d\n", p->flightPrice[seatType]);
            printf("  燃油费：¥%d\n", p->oilPrice);
            printf("  机建费：¥%d\n", p->buildPrice);
            printf("  总计：¥%d\n", totalPrice);
 
            printf("\n确认预订？(1-确认/0-取消)：");
            int confirm;
            scanf("%d", &confirm);
            while(getchar() != '\n');
 
            if(confirm == 1) {
                // 更新座位数
                p->seat[seatType]--;
                // 保存预订信息
                strcpy(currentUser->flightNo, p->flightNo);
                currentUser->seatType = seatType;
                printf("✅ 预订成功！您的航班号：%s\n", currentUser->flightNo);
            } else {
                printf("已取消预订。\n");
            }
            return;
        }
        p = p->next;
    }
 
    printf("未找到航班号 %s！\n", flightNo);
}



//用户取消航班函数
void userCancelFlight(User *currentUser, Flight *flighthead)
{
    if(strlen(currentUser->flightNo) == 0) {
        printf("您没有预订任何航班！\n");
        return;
    }
 
    printf("\n❌  ++========= 取消预订 =========++❌\n");
    printf("您当前预订的航班号：%s\n", currentUser->flightNo);
 
    Flight *p = flighthead->next;
    while(p != NULL) {
        if(strcmp(p->flightNo, currentUser->flightNo) == 0) {
            // 找到航班，显示信息
            printf("\n航班信息：\n");
            printf("  ✈️  航班号：%s\n", p->flightNo);
            printf("  🏢 航司：%s\n", p->airline);
            printf("  🛫 出发地：%s\n", p->start);
            printf("  🛬 目的地：%s\n", p->end);
            printf("  🕐 出发时间：%s\n", p->startTime);
 
            // 计算退票手续费（假设用户预订的是经济舱，可以根据实际情况调整）
            int refundFee = (int)(p->flightPrice[currentUser->seatType] * p->paylow);
            int refundAmount = p->flightPrice[currentUser->seatType] + p->oilPrice + p->buildPrice - refundFee;
 
            printf("\n退票信息：\n");
            printf("  退票手续费：¥%d\n", refundFee);
            printf("  退款金额：¥%d\n", refundAmount);
 
            printf("\n确认取消预订？(1-确认/0-取消)：\n");
            printf("😿😿😿😿求求您不要退票，我会很伤心的！😿😿😿😿");
            int confirm;
            scanf("%d", &confirm);
            while(getchar() != '\n');
 
            if(confirm == 1) {
                // 这里简化处理，实际应该记录用户预订的舱位
                if(p->seat[currentUser->seatType] >= 0) p->seat[currentUser->seatType]++;
                
                // 清空用户预订信息
                currentUser->flightNo[0] = '\0';
                printf("✅ 已取消预订！退款金额：¥%d\n", refundAmount);
            } else {
                printf("已取消退票操作。\n");
            }
            return;
        }
        p = p->next;
    }
 
    printf("未找到您预订的航班信息！\n");
}