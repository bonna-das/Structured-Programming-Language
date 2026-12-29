#include<stdio.h>
#include<string.h>
int main (){
    int number;
    char filter[10];

    typedef struct organizasions{
        char name[50];
        char location[30];
        int employees;
    }organizations;
    
    organizations arr[3];
    
    for(int i=0;i<3;i++){
        printf("Organization no %d\n",i+1);
        printf("Name=");
        scanf("%s",arr[i].name);
        printf("Location=");
        scanf("%s",&arr[i].location);
        printf("Employees=");
        scanf("%d",&arr[i].employees);
        
    }
    printf("Enter a number between 1 to 3:\n");
    scanf("%d",&number);
    printf("Filter by:\n");
    scanf("%s",&filter);

    for(int i=0;i<1;i++){
        for(int j=number-1;j<number;j++){
        if(strcmp(filter,"name")==0){
            printf("Name=%s\n",arr[j].name);
        }
        else if(strcmp(filter,"location")==0){
            printf("Location=%s\n",arr[j].location);
        }
        else if(strcmp(filter,"employees")==0){
            printf("Employees=%d\n",arr[j].employees);
        }
    }
    }
}
