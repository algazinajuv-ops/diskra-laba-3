#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "49.h"

void sieve(int n, int8_t *mu, int *phi, uint16_t *tau){
for(int i=1; i<=n; i++){
mu[i] = 1;
phi[i] = i;
tau[i] = 1;
}

for(int p=2; p<=n; p++){
    if(phi[p]!=p){continue;}

    for(int i=p; i<=n; i+=p){
        int temp = i;
        int power = 0;

        while(temp%p==0){
            temp /= p;
            power++;
        }

        phi[i] -= phi[i]/p;

        if(power>1){mu[i] = 0;}
        else{mu[i] = -mu[i];}

        tau[i] *= power+1;
    }
}
}

void task49(){
int n = 10000000;

int8_t *mu = malloc((n+1)*sizeof(int8_t));
int *phi = malloc((n+1)*sizeof(int));
uint16_t *tau = malloc((n+1)*sizeof(uint16_t));

if(mu==NULL || phi==NULL || tau==NULL){
    printf("ошибка выделения памяти\n");
    free(mu);
    free(phi);
    free(tau);
    return;
}

sieve(n,mu,phi,tau);

int input;

while(1){
    printf("введите число от 1 до %d (0 - выход): ",n);

    if(scanf("%d",&input)!=1 || input==0){break;}

    if(input<1 || input>n){
        printf("некорректный ввод\n");
        continue;
    }

    printf("значение функции Мёбиуса: %d\n",mu[input]);
    printf("значение функции Эйлера: %d\n",phi[input]);
    printf("количество делителей: %d\n",tau[input]);
}

free(mu);
free(phi);
free(tau);
}