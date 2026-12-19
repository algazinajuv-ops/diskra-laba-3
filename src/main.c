#include <stdio.h>
#include <windows.h>
#include "48.h"
#include "49.h"

int main(){
SetConsoleOutputCP(CP_UTF8);
SetConsoleCP(CP_UTF8);

int taskNumber;

printf("    menu\n");
printf("48. номер 48\n");
printf("49. номер 49\n");
printf("0. выход\n");
printf("выберите номер: ");

if(scanf("%d",&taskNumber)!=1){
    printf("некорректный ввод\n");
    return 1;
}

switch(taskNumber){
    case 48:
        task48();
        break;
    case 49:
        task49();
        break;
    case 0:
        return 0;
    default:
        printf("некорректный номер задачи\n");
        return 1;
}

return 0;
}