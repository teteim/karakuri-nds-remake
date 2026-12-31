typedef unsigned short H;
#define REG(n) (*(volatile H*)(0x4000000+(n)))
#define POINT (*(volatile unsigned*)0x23ed000)
static int spi7(int v,int hold){
 REG(0x1c0)=hold?0x8a01:0x8201;
 REG(0x1c2)=v;
 while(REG(0x1c0)&128){}
 return REG(0x1c2)&255;
}
static int sample(int cmd){
 spi7(cmd,1);int a=spi7(0,1);int b=spi7(0,0);
 REG(0x1c0)=0;return ((a<<8)|b)>>3&4095;
}
void pen(void){
 REG(0x208)=0;
 for(;;){
  while(REG(6)>=192){}while(REG(6)<192){}
  if(REG(0x136)&64){POINT=0;continue;}
  int x=sample(0xd0),y=sample(0x90);
  POINT=0x80000000u|(x<<16)|y;
 }
}
