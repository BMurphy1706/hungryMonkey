#include <stdlib.h>
#include <string.h>
#include "hungry_monkey.h"

typedef struct{
  int x;
  int y;
}monkeyLocation;

void dupeMatrix(int field[][FIELD_WIDTH], int dupe[][FIELD_WIDTH]){
  memcpy(dupe,field, FIELD_HEIGHT*FIELD_WIDTH*sizeof(int));
}

monkeyLocation getMonkeyPos(int field[][FIELD_WIDTH]){
  monkeyLocation monkey={0,0};
  for(int x=0;x<FIELD_WIDTH;x++){
    if(field[FIELD_HEIGHT-1][x]==2){
      monkey.x=x;
      monkey.y=FIELD_HEIGHT-1;
    }
  }return monkey;
}

int *getIndexList(int field[][FIELD_WIDTH],int maxVal, int *list, int count){
  if(maxVal==0){
    return list;
  }
  for(int i=0;i<FIELD_HEIGHT;i++){
    for(int j=0;j<FIELD_WIDTH;j++){
      if(field[i][j]==maxVal){
        list[count]=j;
        list = getIndexList(field,maxVal-1,list,count+1);
        return list;
      }
    }
  }
}

int obtainable(int y, int x,monkeyLocation monkeyPos){
  int xMove = monkeyPos.x-x;
  if(xMove<0){xMove=-xMove;}
  int yMove = monkeyPos.y - y;
  if(yMove>=xMove){
    return 1;
  }else{
    return 0;
  }
}

int bestPath(int field[][FIELD_WIDTH],monkeyLocation monkeyPos,int ogMatrix[][FIELD_WIDTH]){
    //Matrix calculatoins
    for(int y=1;y<FIELD_HEIGHT;y++){ //by row
      for(int x=0;x<FIELD_WIDTH;x++){//by col
        int val=ogMatrix[y][x];
        if (val==2){
          val=0;
        }
        int mvVal=0;

        int up=field[y-1][x];         //see if up has a 1
        mvVal=up;
        int left=0;
        int right=0;
        if(x>0){                      //if there is a left
          left=field[y-1][x-1];       //get left val
          if(left>=mvVal){
            mvVal=left;
          }
        }
        if(x<FIELD_WIDTH-1){          //if there is a right val
          right=field[y-1][x+1];      //get right val
          if(right>mvVal){
          mvVal=right;
          }
        }field[y][x]=val+mvVal;
        printf("%d",field[y][x]);
      }printf("\n");
    }
  //Matrix calculated
  //path calculation
  int finalVal=0;
  int finalIDX=0;
  for (int k=0;k<FIELD_HEIGHT;k++){
    for(int i=0;i<FIELD_WIDTH;i++){
      int tempVal=field[k][i];
      if(obtainable(k,i,monkeyPos)==1){
        if((tempVal>finalVal)){
        finalVal=tempVal;
        }
      }
    }
  }
  int *path = malloc(sizeof(int[finalVal]));
  path=getIndexList(field,finalVal,path,0);
  finalIDX=path[0];

  //Found best path
  printf("MONKEY POS X %d\n",monkeyPos.x);
  printf("FINAL VAL: %d\n",finalVal);
  printf("FINAL IDX %d\n",finalIDX);
  if(monkeyPos.x-finalIDX==0){       //If treat directly above  
    return 0;                        //Move forward
  }else if(monkeyPos.x-finalIDX>=1){ //If treat is to the left
  return -1;                         //Move left
  }else {                              //If treat to the right
  return 1;                          //Move right
  }
}

struct monkey_action move_monkey(int field[][FIELD_WIDTH], void *monkey_state){
    // Your code here
  int dupe[FIELD_HEIGHT][FIELD_WIDTH];
  dupeMatrix(field,dupe);
  monkeyLocation monkeyPos = getMonkeyPos(field);
  dupe[monkeyPos.y][monkeyPos.x]=0;
  int direction = bestPath(dupe,monkeyPos,field);
  printf("DIRECTION: %d\n",direction);

  static int stepCount=0;

  struct monkey_action action;
  if(direction==0){
      action.move=MOVE_FWD;
    }else if(direction==-1){
      action.move=MOVE_LEFT;
    }else{
      action.move=MOVE_RIGHT;
    }return action;
}
