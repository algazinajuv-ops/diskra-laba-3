#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "48.h"

int zetaLimit(double s, double eps){
int maxN = 10000000;
double power = -(log(eps)+log(s-1))/(s-1);

if(power>log(maxN)){return -1;}
if(power<=0){return 1;}

int n = (int)ceil(exp(power));
return n;
}

double zetaSum(double s, int n){
double result = 0;

for(int i=n; i>=1; i--){
    result += pow(i,-s);
}

return result;
}

double zetaEuler(double s, int n){
char *used = calloc(n+1,sizeof(char));
if(used==NULL){return -1;}

double result = 0;

for(int p=2; p<=n; p++){
    if(used[p]){continue;}

    result -= log1p(-pow(p,-s));

    if(p<=n/p){
        for(int i=p*p; i<=n; i+=p){
            used[i] = 1;
        }
    }
}

free(used);
return exp(result);
}

void task48(){
double s, eps;

printf("введите s и точность: ");
if(scanf("%lf%lf",&s,&eps)!=2 ||
   !isfinite(s) || !isfinite(eps) ||
   s<=1 || eps<=0){
    printf("некорректный ввод\n");
    return;
}

int n = zetaLimit(s,eps);

if(n==-1){
    printf("для заданной точности нужно больше 10000000 элементов\n");
    return;
}

double sum = zetaSum(s,n);
double product = zetaEuler(s,n);

if(product==-1){
    printf("ошибка выделения памяти\n");
    return;
}

printf("через сумму: %.15g\n",sum);
printf("через произведение Эйлера: %.15g\n",product);
printf("граница вычислений: %d\n",n);
}