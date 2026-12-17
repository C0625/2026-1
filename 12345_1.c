#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_MENU 20
#define MAX_FAV 20
struct Food
{
    int id;
    char name[30];
    char category[20];
    int price;
};
void printMenu();
void randomRecommend(struct Food menu[],int menuCount,struct Food fav[],int*favCount,int*totalExpense);
void budgetRecommend(struct Food menu[],int menuCount,struct Food fav[],int*favCount,int*totalExpense);
void categoryQuery(struct Food menu[],int menuCount);
void luckyFood(struct Food menu[],int menuCount,struct Food fav[],int*favCount,int*totalExpense);
void showFavorites(struct Food fav[],int favCount);
void showExpenseStats(int totalExpense,int mealCount);
void saveFavoriteFile(struct Food fav[],int favCount);
void loadFavoriteFile(struct Food fav[],int*favCount);
void saveExpenseFile(int totalExpense,int menuCount);
void afterChooseFood(struct Food chosen,struct Food fav[],int*favCount,int*totalExpense,int*mealCount);
int main()
{
    srand((unsigned int)time(NULL));
    struct Food menu[MAX_MENU]=
    {
        {1,"滷肉飯","飯類",45},
        {2,"雞腿便當","飯類",110},
        {3,"咖哩飯","飯類",95},
        {4,"牛肉麵","麵類",150},
        {5,"乾意麵","麵類",50},
        {6,"鍋燒意麵","麵類",85},
        {7,"珍珠奶茶","飲料",60},
        {8,"紅茶","飲料",30},
        {9,"鹽酥雞","小吃",75},
        {10,"蛋餅","小吃",40}
    };
    int menuCount=10;
    struct Food fav[MAX_FAV];
    int favCount=0;
    int totalExpense=0;
    int mealCount=0;
    int choice=0;
    loadFavoriteFile(fav,&favCount);
    while(1)
    {
        printMenu();
        printf("請輸入功能編號:");
        scanf("%d",&choice);
        switch(choice)
        {
            case 1:
            randomRecommend(menu,menuCount,fav,&favCount,&totalExpense);
            break;
            case 2:
            budgetRecommend(menu,menuCount,fav,&favCount,&totalExpense);
            break;
            case 3:
            categoryQuery(menu,menuCount);
            break;
            case 4:
            luckyFood(menu,menuCount,fav,&favCount,&totalExpense);
            break;
            case 5:
            showFavorites(fav,favCount);
            break;
            case 6:
            showExpenseStats(totalExpense,mealCount);
            break;
            case 7:
            saveFavoriteFile(fav,favCount);
            saveExpenseFile(totalExpense,mealCount);
            printf("\n已儲存紀錄,感謝使用「今天吃什麼?」系統!\n");
            return 0;
            default:
            printf("\n輸入錯誤,請輸入1到7的數字!\n");
            break;
        }
    }
    return 0;
}
void printMenu()
{
    printf("\n今天吃什麼?\n");
    printf("SMART FOOD RECOMMENDATION SYSTEM\n\n");
    printf("請選擇功能:\n");
    printf("1.美食隨機推薦\n");
    printf("2.依照預算推薦\n");
    printf("3.餐點分類查詢\n");
    printf("4.今日幸運美食\n");
    printf("5.我的收藏清單\n");
    printf("6.每日消費統計\n");
    printf("7.離開系統\n");
}
void afterChooseFood(struct Food chosen,struct Food fav[],int*favCount,int*totalExpense,int*mealCount)
{
    int action=0;
    printf("\n你選中的餐點是:%s(%s,%d元)\n",chosen.name,chosen.category,chosen.price);
    printf("1.加入收藏清單\n");
    printf("2.吃這道餐點(計入今日餐費)\n");
    printf("3.不做任何操作\n");
    printf("請選擇:");
    scanf("%d",&action);
    if(action==1)
    {
        if(*favCount<MAX_FAV)
        {
            fav[*favCount]=chosen;
            (*favCount)++;
            saveFavoriteFile(fav,*favCount);
            printf("已將「%s」加入收藏清單!\n",chosen.name);
        }
        else
        {
            printf("收藏清單已滿!\n");
        }
    }
    else if(action==2)
    {
        *totalExpense+=chosen.price;
        (*mealCount)++;
        saveExpenseFile(*totalExpense,*mealCount);
        printf("已將「%s」(%d元)計入今日餐費!目前累計:%d元\n",chosen.name,chosen.price,*totalExpense);
    }
    else
    {
        printf("已返回主選單\n");
    }
}
void randomRecommend(struct Food menu[],int menuCount,struct Food fav[],int *favCount,int*totalExpense)
{
    int index=rand()%menuCount;
    int mealCount=0;
    printf("\n【美食隨機推薦】\n");
    afterChooseFood(menu[index],fav,favCount,totalExpense,&mealCount);
}
void budgetRecommend(struct Food menu[],int menuCount,struct Food fav[],int*favCount,int*totalExpense)
{
    int budget=0;
    int found=0;
    int mealCount=0;
    printf("\n【依照預算推薦】\n");
    printf("請輸入你的預算(元):");
    scanf("%d",&budget);
    if(budget<=0)
    {
        printf("預算必須大於0!\n");
        return;
    }
    printf("\n符合預算(%d元以下)的餐點:\n",budget);
    for(int i=0;i<menuCount;i++)
    {
        if(menu[i].price<=budget)
        {
            printf("編號%d:%s(%s)-%d元\n",menu[i].id,menu[i].name,menu[i].category,menu[i].price);
            found=1;
        }
    }
    if(found==0)
    {
        printf("目前沒有符合此預算的餐點\n");
    }
    else
    {
        int pickId=0;
        printf("請輸入想選擇的餐點編號(不想選請輸入0):");
        scanf("%d",&pickId);
        if(pickId!=0)
        {
            for(int i=0;i<menuCount;i++)
            {
                if(menu[i].id==pickId&&menu[i].price<=budget)
                {
                    afterChooseFood(menu[i],fav,favCount,totalExpense,&mealCount);
                    return;
                }
            }
            printf("找不到符合預算的該餐點編號\n");
        }
    }
}
void categoryQuery(struct Food menu[],int menuCount)
{
    int catChoice=0;
    char target[20];
    int found=0;
    printf("\n【餐點分類查詢】\n");
    printf("1.飯類\n");
    printf("2.麵類\n");
    printf("3.飲料\n");
    printf("4.小吃\n");
    printf("請選擇分類編號:");
    scanf("%d",&catChoice);
    if(catChoice==1)
    {
        strcpy(target,"飯類");
    }
    else if(catChoice==2)
    {
        strcpy(target,"麵類");
    }
    else if(catChoice==3)
    {
        strcpy(target,"飲料");
    }
    else if(catChoice==4)
    {
        strcpy(target,"小吃");
    }
    else
    {
        printf("分類編號輸入錯誤!\n");
        return;
    }
    printf("\n【%s】餐點列表:\n",target);
    for(int i=0;i<menuCount;i++)
    {
        if(strcmp(menu[i].category,target)==0)
        {
            printf("-%s:%d元\n",menu[i].name,menu[i].price);
            found=1;
        }
    }
    if(found==0)
    {
        printf("此分類目前沒有餐點\n");
    }
}
void luckyFood(struct Food menu[],int menuCount,struct Food fav[],int*favCount,int*totalExpense)
{
    int index=rand()%menuCount;
    int luck=rand()%3;
    int mealCount=0;
    printf("\n【今日幸運美食】\n");
    if(luck==0)
    {
        printf("今日運勢:大吉!這道美食會帶給你滿滿元氣!\n");
    }
    else if(luck==1)
    {
        printf("今日運勢:中吉!今天適合好好享受這一餐!\n");
    }
    else
    {
        printf("今日運勢:小吉!簡單美味也很幸福!\n");
    }
    afterChooseFood(menu[index],fav,favCount,totalExpense,&mealCount);
}
void showFavorites(struct Food fav[],int favCount)
{
    printf("\n【我的收藏清單】\n");
    if(favCount==0)
    {
    printf("目前還沒有收藏任何餐點\n");
    return;
    }
    for(int i=0;i<favCount;i++)
   {
    printf("%d.%s(%s)-%d元\n",i+1,fav[i].name,fav[i].category,fav[i].price);
   }
}
void showExpenseStats(int totalExpense,int mealCount)
{
    printf("\n【每日消費紀錄】\n");
    printf("今日以記錄餐點數:%d份\n",mealCount);
    printf("今日累計餐費:%d元\n",totalExpense);
    if(mealCount>0)
    {
        printf("平均每份花費:%d元\n",totalExpense);
    }
}
void saveFavoriteFile(struct Food fav[],int favCount)
{
    FILE*fp=fopen("favorites.txt","w");
    if(fp==NULL)
    {
        printf("無法開啟 favorites.txt儲存收藏!\n");
        return;
    }
    fprintf(fp,"%d\n",favCount);
    for(int i=0;i<favCount;i++)
    {
        fprintf(fp,"%d %s %s %d\n",fav[i].id,fav[i].name,fav[i].category,fav[i].price);
    }
    fclose(fp);
}
void loadFavoriteFile(struct Food fav[],int*favCount)
{
    FILE*fp=fopen("favorites.txt","r");
    if(fp==NULL)
    {
        *favCount=0;
        return;
    }
    if(fscanf(fp,"%d",favCount)!=1)
    {
        *favCount=0;
        fclose(fp);
        return;
    }
    for(int i=0;i<*favCount&&i<MAX_FAV;i++)
    {
        fscanf(fp,"%d %s %s %d",&fav[i].id,fav[i].name,fav[i].category,&fav[i].price);
    }
    fclose(fp);
}
void saveExpenseFile(int totalExpense,int mealCount)
{
    FILE*fp=fopen("expense.txt","w");
    if(fp==NULL)
    {
        printf("無法開啟expense.txt儲存消費紀錄!\n");
        return;
    }
    fprintf(fp,"餐數:%d,總花費:%d元\n",mealCount,totalExpense);
    fclose(fp);
}