// The menu cursor is independent of the stock mode and never indexes factory tables.
#include "atlas010.h"
static U blend(U c,U bg,U a){
 U out=0;
 for(U i=0;i<16;i+=i==5?6:5){
  U mask=i==5?63:31;
  out|=((((c>>i)&mask)*a+((bg>>i)&mask)*(255-a)+127)/255)<<i;
 }
 return out;
}
static EXT void sprite(int id,int x,int y,U bg){
 if(id==2){
  U lo=X.theme?ACCENT:0x07f6;
  panel(x-25,y-24,43,41,0x0884,FG);
  box(x-20,y-19,33,12,lo);
  for(int j=0;j<8;j++)box(x-19+j*4,y-19,2,10,0x0884);
  box(x-20,y-5,33,4,FG);box(x-16,y,25,7,FG);box(x-13,y+8,18,5,lo);
  box(x-11,y+17,14,5,FG);box(x-8,y+22,8,5,lo);
  panel(x-1,y-3,30,30,lo,0);
  for(int j=0;j<7;j++)box(x+4+j,y+10+j,3,4,0);
  for(int j=0;j<13;j++)box(x+10+j,y+16-j,3,4,0);
  return;
 }
 const B *p=art;
 for(int k=0;k<id-(id>2);k++)p+=2+p[0]+256*p[1];
 int size=p[2],colors=p[3];p+=4;
 H pal[64];
 for(int i=0;i<colors;i++,p+=3){
  U c=p[0]+256*p[1];
  if(X.theme){
   int r=c>>11,g=(c>>5)&63,b=c&31;
   c=(r>20&&g>42&&b>20)?FG:(r>=16||g>=31||b>=16)?ACCENT:g>12?FRAME:0;
  }
  pal[i]=blend(c,ink(bg),p[2]);
 }
 U left=0,c=0;
 for(int j=0;j<size;j++){
  F(0xe448)(x-size/2,y-size/2+j);F(0xea5c)();
  for(int i=0;i<size;i++){
   if(!left){U d=*p++;left=1+(d>>6);if(left==4)left+=*p++;c=pal[d&63];}
   --left;LCD=c;
  }
 }
}
static void mark(int kind,int x,int y){
 if(X.theme){
  U w=kind?34:26;
  panel(x-w/2,y-6,w,19,SELECTED,FRAME);
  txt(x-(kind?12:8),y-5,kind?"AAP":"XT",kind?FG:ACCENT,SELECTED);return;
 }
 static const B letters[][7]={{17,17,10,4,10,17,17},{31,4,4,4,4,4,4},{14,17,17,31,17,17,17},{30,17,17,30,16,16,16}};
 int n=kind?3:2,w=n*7-2;x-=w/2;
 box(x-4,y-3,w+8,13,0x10e4);box(x-6,y-1,w+12,9,0x10e4);
 for(int j=0;j<7;j++){
  F(0xe448)(x,y+j);F(0xea5c)();
  for(int i=0;i<n;i++){
   int mask=letters[kind?2+(i==2):i][j];
   for(int k=0;k<7;k++)LCD=mask&(16>>k)?kind?0x65ff:0xfe68:0x10e4;
  }
 }
}
static const char *const titles[][2]={
 {"Scan","Поиск"},{"Cable Test","Распиновка"},{"QC Test","Обжим"},{"Flash","Порт"},
 {"Length","Длина"},{"Cable Diag","Диагностика"},{"PoE","PoE"},{"PoE Scope","График PoE"},
 {"Speed","Скорость"},{"Link Monitor","Монитор"},{"Link Quality","Качество"},{"System","Система"},
 {"System Info","Сведения"},{"Settings","Настройки"},{"AAP Settings","Опции AAP"},{"Field Bot","Напарник"}};
static void tile(int i){
 U j=i%4,sel=S.choice==i,b=sel?GOLD:PANEL;
 int x=61+(j%2)*118,y=(j/2)*137;
 F(0x10184)(j,sel);
 const char *name=titles[i][S.ru];int n=0;
 for(const char *p=name;*p;p++)if(((B)*p&192)!=128)n++;
 txt(x-4*n,50+140*(j/2),name,FG,b);
 sprite(i,x,106+y,b);
 if(i!=11)mark(i==5||i==7||i==9||i==10,x,148+y);
}
void top_port(U unused,U on){
 for(int i=0;i<5;i++)box(104+i,3+i,33-2*i,1,on?0x7e0:0);
}
static U port(U i){return i==0?3:i<3?0:i<11?1:2;}
// HOME only. The physical connector sits on the top or right edge of the LCD.
static void outer_corners(void){
 // Parallel to the clipped corners on the four tiles.
 for(int y=0;y<12;y++){
  int n=12-y;
  box(0,25+y,n,1,0);box(240-n,25+y,n,1,0);
  box(0,319-y,n,1,0);box(240-n,319-y,n,1,0);
 }
}
static void home_slot(U top, int center){
 // Cross section from the edge of the display inwards.
 static const B span[]={20,21,21,21,20,19,18,17,16,15,14,13};
 static const B gap[] ={0,0,18,18,17,16,15,14,13,12,0,0};
 // A two-pixel black keyline separates the bezel from either tile fill.
 if(!top){
  box(236,center-23,4,47,0);
  for(int t=4;t<14;t++){
   int half=27-t;
   box(239-t,center-half,1,2*half+1,0);
  }
 }
 for(int t=top?0:1;t<12;t++){
  int r=span[t],w=gap[t];
  int x=top?center-r:239-t,y=top?t+3:center-r;
  U c= t==(top?0:1)||t==11?BORDER:PANEL;
  box(x,y,top?2*r+1:1,top?1:2*r+1,c);
  if(t>0 && t<11){
   box(x,y,1,1,BORDER);box(top?x+2*r:x,top?y:y+2*r,1,1,BORDER);
  }
  if(w)box(top?center-w:x,top?y:center-w,top?2*w+1:1,top?1:2*w+1,0);
 }
}
static EXT void scale16(int x,int y,int span,int steps,int hot){
 for(int j=0;j<=steps;j++){
  int major=!(j%4);
  box(x+j*span/steps,y,major?2:1,major?5:3,major?ACCENT:0x3351);
 }
 if(hot>=0)box(x+hot*span/steps-3,y,8,5,ACCENT);
}
static EXT void corners(int x,int y,int w,int h,U c){
 for(int i=0;i<4;i++){
  box(x+(i&1?w-8:0),y+(i&2?h-2:0),8,2,c);
  box(x+(i&1?w-2:0),y+(i&2?h-8:0),2,8,c);
 }
}
static EXT void vector_tile(int i){
 int x=4+117*(i%2),y=37+141*((i/2)%2),sel=i==S.choice;
 U bg=sel?SELECTED:SURFACE,edge=sel?ACCENT:FRAME;
 box(x,y,112,136,0);
 box(x,y+8,112,120,edge);
 box(x+1,y+8,110,120,bg);
 for(int j=0;j<8;j++){
  box(x+8-j,y+j,96+2*j,1,edge);box(x+8-j,y+135-j,96+2*j,1,edge);
  if(j){box(x+9-j,y+j,94+2*j,1,bg);box(x+9-j,y+135-j,94+2*j,1,bg);}
 }
 if(sel){
  for(int j=1;j<8;j++)box(x+8-j,y+j,96+2*j,1,edge);
  box(x,y+8,112,20,edge);
  for(int j=0;j<3;j++)box(x+8+5*j,y+126,3,3,edge);
 }
 int n=0;const char *name=titles[i][S.ru];
 for(const char *p=name;*p;p++)if(((B)*p&192)!=128)n++;
 txt(x+55-4*n,y+7,name,sel?0:FG,sel?edge:bg);
 sprite(i,x+55,y+67,bg);
 if(i!=11)mark(i==5||i==7||i==9||i==10,x+55,y+113);
}
static EXT void row16(int i){
 int y=143+(i%4)*43;U sel=i==S.choice,b=sel?SELECTED:SURFACE;
 box(4,y,222,40,b);box(4,y,4,40,sel?ACCENT:FRAME);
 char tag[3]={'0'+(i+1)/10,'0'+(i+1)%10,0};
 txt(20,y+11,tag,sel?ACCENT:GRAY,b);
 txt(53,y+11,titles[i][S.ru],sel?FG:GRAY,b);
 if(sel){
  box(9,y+1,216,1,0x2353);box(9,y+38,216,1,0x2353);
  box(11,y+7,34,26,ACCENT);txt(20,y+11,tag,0,ACCENT);
  for(int j=0;j<3;j++)for(int k=0;k<7;k++){
   box(190+9*j+k,y+13+k,3,2,j==2?ACCENT:0x3414);
   box(190+9*j+k,y+25-k,3,2,j==2?ACCENT:0x3414);
  }
 }else box(44,y+10,1,20,FRAME);
}
static EXT void terminal(int old){
 int i=S.choice,all=old<0||i/4!=old/4;
 if(old<0){box(0,24,240,296,0);box(0,24,240,1,FRAME);}
 if(X.theme==1){
  box(4,31,222,102,SURFACE);corners(4,31,222,102,ACCENT);
  scale16(19,35,192,32,-1);
  box(86,50,1,62,FRAME);
  box(94,79,106,1,0x3391);
  box(94,79,20,2,ACCENT);
  for(int n=0;n<12;n++)box(20+n*16,121,13,4,n==i?ACCENT:(n/4==i/4?0x2b74:FRAME));
  sprite(i,49,82,SURFACE);
  txt(94,57,titles[i][S.ru],FG,SURFACE);
  char idx[]={'0'+(i+1)/10,'0'+(i+1)%10,' ','/',' ','1','2',0};
  txt(94,88,idx,GRAY,SURFACE);
  if(i!=11)mark(i==5||i==7||i==9||i==10,191,93);
  if(!X.botOff)bot_mini(195,48,SURFACE);
  for(int j=i&~3;j<(i&~3)+4;j++)if(all||j==old||j==i)row16(j);
  box(226,60,14,170,0);
 }else{
  for(int j=0;j<3;j++)box(95+j*18,29,14,3,j==i/4?ACCENT:FRAME);
  if(!X.botOff)bot_micro(10,26);
  if(all)for(int j=i&~3;j<(i&~3)+4;j++)vector_tile(j);
  else{
   vector_tile(old);vector_tile(i);
   if(port(old)<2&&port(old)!=port(i))vector_tile((i&~3)+port(old)*2+1);
  }
  box(233,58,7,175,0);
 }
 if(i==0){home_slot(1,120);for(int j=0;j<5;j++)box(104+j,6+j,33-2*j,1,0x7e0);}
 else box(98,3,45,12,0);
 if(port(i)<2){home_slot(0,86+116*port(i));F(0x5104)(port(i),1);}
}
static void paint(int old){
 if(X.theme){U saved=W(0x20000190);terminal(old);W(0x20000190)=saved;return;}
 int i=S.choice;
 U save=W(0x20000190);
 if(old<0||i/4!=old/4){
  for(int k=0;k<3;k++){
   H16(0x20000190)=k==i/4?0x7e0:0;F(0xe608)(93+23*k,28,0);
   if(k!=i/4){H16(0x20000190)=BORDER;F(0xe608)(93+23*k,28,1);}
  }
  for(int k=0;k<4;k++)tile((i&~3)+k);
 }else{
  tile(old);tile(i);
  if(port(old)<2&&port(old)!=port(i))tile((i&~3)+port(old)*2+1);
 }
 if(old<0)outer_corners();
 if(old<0 || port(old)!=port(i)){
  if(i==0){home_slot(1,120);for(int j=0;j<5;j++)box(104+j,6+j,33-2*j,1,0x7e0);}
  else box(98,3,45,12,0);
  for(int n=0;n<2;n++){
   int center=86+116*n;
   if(port(i)!=n){
    box(236,center-23,3,47,0);
    box(239,center-23,1,47,PANEL);
   }
  }
 }
 if(port(i)<2){
  home_slot(0,86+116*port(i));
  F(0x5104)(port(i),1);
 }
 W(0x20000190)=save;
}
void home_tiles(U update){
 if(mode!=2||S.screen||busy())return;
 if(S.choice>=12)S.choice=0;
 paint(-1);
}
static void sysitem(int j){
 int y=55+j*57;U sel=X.system==j,b=sel?GOLD:PANEL;
 if(X.theme){
  box(9,y,219,51,b);
  if(X.theme==1){
   box(9,y,4,51,sel?ACCENT:FRAME);
   if(sel){corners(14,y,214,51,ACCENT);}
  }
  else corners(9,y,219,51,sel?ACCENT:FRAME);
 }else panel(9,y,219,51,b,sel?0xffe0:BORDER);
 if(j==3){
  box(22,y+6,40,39,X.theme?0x0842:BG);
  bot_mini(30,y+13,X.theme?0x0842:BG);
  char lv[8];
  if(X.botOff){lv[0]='O';lv[1]='F';lv[2]='F';lv[3]=0;}
  else F(0x138c)(lv,"L%d",(int)bot_level(X.botXp));
  txt(172,y+18,lv,X.botOff?GRAY:(X.theme?ACCENT:YEL),b);
 }else sprite(j+12,43,y+25,b);
 txt(81,y+18,titles[j+12][S.ru],FG,b);
 txt(208,y+18,">",sel?0xffe0:GRAY,b);
}
static void menu(void){
 head(titles[11][S.ru]);if(!X.theme)F(0x62fc)();
 for(int j=0;j<4;j++)sysitem(j);
 if(X.theme==1)hint16(288,L("[M] Open    [Power] Back","[M] Выбор  [Power] Назад"),BG);
 else txt(16,288,L("[M] Open    [Power] Back","[M] Выбор  [Power] Назад"),X.theme?ACCENT:FG,X.theme?0:PANEL);
}
