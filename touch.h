static int axis93(int v,int i){
 volatile H *p=(volatile H*)0x27ffcd8;
 int a=p[i],b=p[i+3],c=(p[2]>>(i*8))&255,d=(p[5]>>(i*8))&255;
 if(b-a<900||b>4095||d-c<60||d>255)return i?v*192>>12:v>>4;
 int z=(v-a)*(d-c);
 return c+(z<0?-(int)((unsigned)-z/(b-a)):(int)((unsigned)z/(b-a)));
}
static int touch93(int *x,int *y){
 static int pressed;
 unsigned v=*(volatile unsigned*)0x23ed000;
 if(!(v>>31)){pressed=0;return 0;}
 if(pressed)return 0;
 pressed=1;*x=axis93((v>>16)&4095,0);*y=axis93(v&4095,1);return 1;
}
