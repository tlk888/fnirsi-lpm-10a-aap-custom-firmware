// GUI only. No changes to clocks, calibration or persistent settings. N32G45x SDK ADC1_TEMP.
#define T17 X.store.temp
#define ADC17(off) W(0x40020800u+(off))
#define REF17 W(0x40001820u)
static EXT void temp_reset(void){
 T17.run=T17.err=T17.n=T17.ref=T17.raw=T17.mv=T17.cal=T17.chip=0;
 T17.ctrl1=T17.ctrl2=T17.ctrl3=0;
}
static EXT U temp_channel(U ch,U seq){
 ADC17(0x34)=(seq&~31u)|ch;
 U sum=0,lo=65535,hi=0;
 for(int i=0;i<8;i++){
  ADC17(0)=0x7d; // W0C ENDC
  ADC17(8)|=0x500000;
  U budget=4096;
  while(!(ADC17(0)&2))if(!--budget)return ~0u;
  U v=ADC17(0x4c)&65535;
  if(i<2)continue;
  if(v<lo)lo=v;
  if(v>hi)hi=v;
  sum+=v;
 }
 return (sum-lo-hi+2)/4;
}
// Called under the same scheduler critical section as the stock single-shot path.
// No RTOS timers, flash writes, drawing, clock changes or ADC reinitialisation here.
static EXT U temp_read(volatile Temp17 *z){
 if(!(W(0x40021014)&0x1000))return 1;
 U status=ADC17(0),a=ADC17(4),b=ADC17(8),c=ADC17(0x58);
 z->ctrl1=a;z->ctrl2=b;z->ctrl3=c;
 if((status&0x0e)||(a&0xffffe0)||(b&0x6e8907)!=0x0e0001||
    (c&0x723)!=0x23||(ADC17(0x2c)&0xf00000))return 2;
 z->chip=W(0xe0042000);
 z->cal=W(0x1ffff7d0)&65535;
 U seq=ADC17(0x34),s1=ADC17(12),s3=ADC17(0x5c),ref=REF17;
 ADC17(8)=b|0x800000;
 REF17=ref|1024;
 ADC17(12)=s1|0x1c0000;
 ADC17(0x5c)=s3|7;
 for(U i=0;i<4096;i++)__asm volatile("nop");
 U raw=temp_channel(16,seq);
 U r=raw==~0u?0:temp_channel(18,seq);
 ADC17(0x34)=seq;
 ADC17(12)=s1;
 ADC17(0x5c)=s3;
 ADC17(8)=b;
 REF17=(REF17&~1024u)|(ref&1024);
 ADC17(0)=status|0x4d; // clear only new regular STR, ENDC, ENDCA
 if(raw==~0u)return 3;
 z->raw=raw;
 if(r==~0u)return 4;
 z->ref=r;
 return 0;
}
static EXT int temp_calibrated(volatile Temp17 *z){return z->cal>=1300&&z->cal<=2000;}
static EXT U temp_calc(volatile Temp17 *z){
 U r=z->ref;
 if(r<1250||r>2600)return 5;
 if(z->raw<1||z->raw>=4095)return 6;
 int vs=(z->raw*12000+r/2)/r; // 0.1 mV units, nominal internal reference
 z->mv=(vs+5)/10;
 int cal=temp_calibrated(z);
 int v30=cal?(z->cal*33000+2047)/4095:13200;
 int delta=(v30-vs)*10;
 int v=(cal?285:300)+(delta+(delta<0?-20:20))/41;
 if(v< -400||v>1250)return 6;
 z->now=v;
 if(!z->n||z->lo>v)z->lo=v;
 if(!z->n||z->hi<v)z->hi=v;
 ++z->n;
 return 0;
}
static EXT void cache17(volatile Temp17 *v,U err){
 X.thermAt=(H)(ticks>>8);
 if(err){X.therm=0;return;}
 int n=v->now;
 X.therm=41+(n+(n<0?-5:5))/10;
}
// The dedicated page owns its session. Normal status sampling must never
// use the overlapping network history or keep the power timer awake.
static EXT void auto17(void){
 if(!X.theme||busy()||mode<2||mode==3||mode>11||(S.screen==INFO&&X.infoPage==2))return;
 if((H)((ticks>>8)-X.thermAt)<15&&(X.therm||X.thermAt))return;
 if((mode==4&&testing)||mode==8)return;
 Temp17 sample;
 sample.n=0;
 enter();
 U err=temp_read(&sample);
 leave();
 if(!err)err=temp_calc(&sample);
 cache17(&sample,err);
}
static EXT void temp_poll(void){
 T17.raw=T17.ref=T17.mv=0;
 T17.at=ticks;
 enter();
 U err=temp_read(&T17);
 leave();
 if(!err)err=temp_calc(&T17);
 T17.err=err;cache17(&T17,err);
 if(!err&&T17.n==1)bot_ev(BOT_TEMP,0);
 if(err||T17.n>=900)T17.run=0;
 else awake();
}
static EXT void temp_num(int x,int y,int v,U color){
 if(v<0){t(x,y,"-",color);v=-v;x+=8;}
 val(x,y,v,1,color);
}
static EXT void temp_hex(int y,U v){
 hex4(137,y,v>>16);hex4(169,y,v);
}
static EXT void temp_page(void){
 U err=T17.err,valid=T17.n&&!err;
 sheet(L("MCU Temp  3/3","Темп. МК  3/3"));
 t(15,61,"ADC1",BLUE);
 if(err){
  const char *why=err==1?"ADC1 OFF":err==2?"ADC1 CONFIG":err==3?"TIMEOUT 16":err==4?"TIMEOUT 18":err==5?"VREF RANGE":"TEMP RANGE";
  t(107,61,why,RED);
 }else t(127,61,T17.run?L("RUN","ЗАМЕР"):valid?L("HOLD","СТОП"):L("READY","ГОТОВ"),T17.run?GREEN:YEL);
 if(err==1||err==2){
  t(15,85,"ADC1 CTRL1",GRAY);temp_hex(85,T17.ctrl1);
  t(15,109,"ADC1 CTRL2",GRAY);temp_hex(109,T17.ctrl2);
  t(15,133,"ADC1 CTRL3",GRAY);temp_hex(133,T17.ctrl3);
  t(15,181,L("Check ADC1 settings","Проверить режим АЦП"),YEL);
 }else{
  t(15,85,L("MCU TEMP  C","Темп. МК  C"),FG);
  if(valid)temp_num(137,85,T17.now,GREEN);else t(137,85,"--.-",GRAY);
  t(15,109,L("MIN / MAX","Мин / макс"),GRAY);
  if(valid){temp_num(105,109,T17.lo,FG);temp_num(164,109,T17.hi,FG);}
  else t(105,109,"--.-   --.-",GRAY);
  t(15,133,"ADC1 IN16",GRAY);t(15,157,"VREF IN18",GRAY);
  t(15,181,"VSENSE mV",GRAY);t(15,205,"V30",GRAY);
  t(15,229,"MCU ID",GRAY);
  if(valid||err){
   num(137,133,T17.raw,FG);num(137,157,T17.ref,FG);
   if(T17.mv)num(137,181,T17.mv,FG);else t(137,181,"----",GRAY);
   t(55,205,temp_calibrated(&T17)?"CAL":"NOM",YEL);num(137,205,T17.cal,FG);
   temp_hex(229,T17.chip);
  }else for(int y=133;y<=229;y+=24)t(137,y,"----",GRAY);
 }
 if(err)t(15,253,L("Stopped. Check readings","Стоп. Проверьте данные"),YEL);
 else if(valid){t(15,253,L("Samples","Замеров"),GRAY);num(137,253,T17.n,BLUE);}
 else t(15,253,L("Manual sampling","Ручной замер"),GRAY);
 foot(T17.run?L("[M] Stop   [Power] Back","[M] Стоп  [Power] Назад"):L("[M] Start  [Power] Back","[M] Пуск  [Power] Назад"));
}
