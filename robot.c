#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<string.h>
#include<time.h>

typedef struct robot
{
  int x;
  int y;
  char oriontation[20];
}robot;

typedef struct rule
{
  int x;
  int y; 
  char oriontation[20];
  int trash;
  char action[20];
  struct rule *next;
}rule;

rule *creatRule(int x, int y , char oriontation[20] , bool trash , char *action)
{
  rule *newRule = (rule *)malloc(sizeof(rule));
  if(newRule == NULL){
    printf("cannot creat a node");
    exit(0);
  }
  newRule->x = x;
  newRule->y =  y;
  strcpy(newRule->oriontation, oriontation);
  newRule->trash = trash;
  strcpy(newRule->action,action);
  newRule->next = NULL;
  return newRule;
}

void addRule(rule **head, rule *newrule)
{
    if(*head == NULL) {
        *head = newrule;
        return;
    }
    rule *temp = *head;
    while(temp->next != NULL){   
        temp = temp->next;
    }
    temp->next = newrule;
}
void diplayRules(rule *head){
  if(head == NULL)
  printf("\n no rules yet \n");
  else
    while (head != NULL)
    {
      printf("\n\n x= %d y= %d ori : %s trash ? : %d  action: %s \n ",head->x,head->y,head->oriontation,head->trash,head->action);
      head = head->next;
    }
    
}
void turn(robot cleaner)
{ 
  if(strcmp(cleaner.oriontation,"UP"))
     {strcpy(cleaner.oriontation,"RIGHT");
       }
   else {   
   if(strcmp(cleaner.oriontation,"RIGHT"))
       {
        strcpy(cleaner.oriontation,"DOWN");
       }
   else {
   if(strcmp(cleaner.oriontation,"DOWN"))
       strcpy(cleaner.oriontation,"LEFT");
    else {
    if(strcmp(cleaner.oriontation,"LEFT"))
       {strcpy(cleaner.oriontation,"RIGHT");
      }
    }
  }
 }
}

rule *matchingRule(int i, int j, char orientation[20], rule *myrules , int space[4][4])
{
    int highestPriority = -1;
    rule *bestRule = NULL;

    while (myrules != NULL)
    {
        if (myrules->x == i && myrules->y == j && strcasecmp(myrules->oriontation, orientation) ==  0)
        {
            int p = 0;
            if(space[i][j] == 1) {
            if (strcasecmp(myrules->action, "SUCK") == 0) p = 3;
           }
            else if (strcasecmp(myrules->action, "TURN") == 0) p = 2;
            else if (strcasecmp(myrules->action, "MOVE") == 0) p = 1;

            if (p > highestPriority)
            {
                highestPriority = p;
                bestRule = myrules;
            }
        }

        myrules = myrules->next;
    }

    if (bestRule != NULL)
    {
        printf("Applied rule: x=%d y=%d orientation=%s action=%s\n",
                bestRule->x, bestRule->y,
                bestRule->oriontation, bestRule->action);
        return bestRule;
    }

    printf("No matching rules found.\n");
    return NULL;
}


void displaysapce(int space[4][4])
{
   for(int i =0; i<4; i++)
   {
    for(int j=0; j<4; j++)
    {
      printf("[ %d ]", space[i][j]);
    }
    printf("\n");
   }
}

bool visited()
{

}

int main() 
{
  int space[4][4];
    srand(time(NULL));
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            space[i][j] = rand() % 2;  
        }
    }

    displaysapce(space);

  robot cleaner;
  cleaner.x = rand()%4;
  cleaner.y = rand()%4;
  strcpy(cleaner.oriontation,"up");

  printf("\n the robot oriontation : %s \n x: %d \n y:%d", cleaner.oriontation ,cleaner.x,cleaner.y);

  rule *head = NULL;
  int x, y;
  char orientation[10]; 
  int trash;
  char action[10];
  FILE *f = fopen("rules3.txt","r");

  if(f == NULL)
  {
    printf("\n cannot open file \n");
    return 0;
  }
  
  while(fscanf(f,"%d %d %s %d %s",&x,&y,orientation,&trash,action)==5)
  {
   rule *newRule = creatRule(x,y,orientation,trash,action);
   addRule(&head,newRule);
  }


     fclose(f);
    // diplayRules(head);
    
    printf("\n \n give position and orintation : ");
     printf("\nx: ");
    scanf("%d",&x);
    printf("\ny: ");
    scanf ("%d",&y);
    printf("\norientation: ");
    scanf("%s",orientation);

    printf("\n rules that can be aplayed: ");
    matchingRule(x,y,orientation,head,space);

       return 0;
}


 