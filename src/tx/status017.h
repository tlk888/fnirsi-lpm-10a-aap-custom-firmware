// Columns 98..142 belong to the Scan jack. Keep both data clusters independent.
static EXT void auto17(void);
static EXT void status17(void){
 U on=V(0x20002cec),ac=X.theme==1?0x4dff:0x47f3;
 U n=S.cpuPct?S.cpuPct-1:0;
 char label[5];
 U len=n==100?4:n>=10?3:2;
 if(!S.cpuPct){label[0]='-';label[1]='-';label[2]='%';len=3;}
 else{
  if(len==4)label[0]='1';
  if(len>=3)label[len-3]='0'+n/10%10;
  label[len-2]='0'+n%10;label[len-1]='%';
 }
 // Emit complete scan lines for a non-flickering meter with legible white digits.
 static const H speaker[15]={0x100,0x180,0x1c0,0x1e0,0x1f7,0x1f7,0x1f7,0x1f7,0x1f7,0x1f7,0x1f7,0x1e0,0x1c0,0x180,0x100};
 static const B sensor[]={28,34,34,34,34,42,42,42,42,42,42,73,93,93,73,34,28};
 int v=X.therm-41;
 U mag=v<0?-v:v;
 U digits=(v<0)+(mag>99?3:mag>9?2:1);
 for(int y=0;y<17;y++){
  F(0xe448)(2,y+4);F(0xea5c)();
  int dy=y>8?y-8:8-y;
  for(int x=0;x<96;x++){
   U color=0;
   if(x<15){
    if(dy<=7&&((speaker[y-1]>>x)&1))color=on?FG:0xadd9;
    if(on&&dy<=5&&x>=11&&x>=(dy>=5?11:dy>=3?12:13)&&x<=(dy>=5?12:dy>=3?13:14))color=ac;
    if(!on&&x>=10&&dy<=2&&(x==12+dy||x==12-dy))color=RED;
   }else if(x>=17&&x<=54){
    int q=x-17;
    if(q==0||q==37||y==0||y==16)color=FRAME;
    else if(q>=4&&q<34&&y>=3&&y<=13&&((q-4)%3)!=2)
     color=(q-4)/3<(n+5)/10?(X.theme==1?0x0353:0x0349):0x1104;
    int u=q-(19-(int)len*4);
    if(u>=0&&u<(int)len*8&&y<16){
     const B *glyph=(const B*)0x080661b0+(label[u/8]-32)*16;
     if(glyph[2*(u%8)+(y>>3)]&(128>>(y&7)))color=FG;
    }
   }else if(x>=58&&x<65&&digits<=2&&((sensor[y]>>(6-(x-58)))&1))color=ac;
   LCD=color;
  }
 }
 char temp[5];int i=0;
 if(!X.therm){temp[i++]='-';temp[i++]='-';}
 else{
  if(v<0)temp[i++]='-';
  if(mag>=100)temp[i++]='1';
  if(mag>=10)temp[i++]='0'+mag/10%10;
  temp[i++]='0'+mag%10;
 }
 temp[i]=0;txt(84-8*i,4,temp,FG,0);
 box(85,7,2,1,FG);box(84,8,1,2,FG);box(87,8,1,2,FG);box(85,10,2,1,FG);
 txt(89,4,"C",FG,0);
}
