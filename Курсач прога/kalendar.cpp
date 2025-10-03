#include <time.h>
#include <stdio.h>
FILE *kalendar;
int Month(int NomerMes)
{
    if(NomerMes == 1 || NomerMes == 3 || NomerMes == 5 || NomerMes == 7 || NomerMes == 8 || NomerMes == 10 || NomerMes == 12)
    {
        return 31;
    }
    if(NomerMes == 2)
    {
        return 28;
    }
    else
    {
        return 30;
    }
}

void Print(int year)
{
    const char* mes[12] = {"Yanvar'","Fevral'", "Mart", "Aprel'", "Maj", "Iyun'", "Iyul'", "Avgust", "Sentyabr'", "Oktyabr'", "Noyabr'", "Dekabr'"};
    int Weekday = (year-1) * 365 ;
    for (int i = 1; i < year; i++)
    {
        if (i%4 == 0 && i % 100 != 0 || i % 400 == 0) Weekday++;
    }
    Weekday %= 7;
    printf("_______________________________________________________\n");
    for(int i = 0; i < 12; i++)  //цикл печатает месяц
    {
        printf("\nMonth: %s\n\n", mes[i]);
        fprintf(kalendar,"\nMonth: %s\n\n", mes[i]);
        int n = Month(i+1);

        if(i == 1 && (year%4 == 0 && year%100 != 0 || year%400 == 0))
        {
            n++;
        }
        printf("|Mon|\t|Tue|\t|Wed|\t|Thu|\t|Fri|\t|Sat|\t|Sun|\n");
        fprintf(kalendar,"|Mon|\t|Tue|\t|Wed|\t|Thu|\t|Fri|\t|Sat|\t|Sun|\n");
        for(int j = 0; j < Weekday; j++)  //табуляция дней
        {
            printf("\t");
            fprintf(kalendar,"\t");
        }
        for(int j = 1; j <= n ; j++)  //печатает дни недели
        {
            printf("%d\t", j);
            fprintf(kalendar,"%d\t", j);
            if(6 == Weekday)
            {
                printf("\n");
                fprintf(kalendar,"\n");
            }
            Weekday++;
            Weekday %=7;

        }
        printf("\n");
        fprintf(kalendar,"\n");
        printf("_______________________________________________________\n");
        fprintf(kalendar,"_______________________________________________________\n");
    }

}

int main()
{
    int p;
    kalendar = fopen("kalendar.txt","w");
    printf("Enter year: ");
    scanf("%d",&p);
    fprintf(kalendar,"YEAR: %d\n", p);
    Print(p);
    fclose(kalendar);
}
