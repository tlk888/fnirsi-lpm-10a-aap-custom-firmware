// Field Companion ("Field Bot" / "Напарник") — lightweight living robot-tester avatar.
// All functions live in .radar so the .app budget remains untouched.
enum {
 BOT_CABLE_OK=1, BOT_CABLE_FAULT, BOT_WIGGLE_STEP, BOT_WIGGLE_FAULT,
 BOT_QC, BOT_SCAN, BOT_FLASH, BOT_DIAG, BOT_POE, BOT_POE_DIP,
 BOT_LINK, BOT_LINK_FAULT, BOT_TEMP
};
enum {
 MOOD_OFF=0, MOOD_CHARGE, MOOD_LOWBAT, MOOD_HOT, MOOD_COLD,
 MOOD_LEVELUP, MOOD_ALERT, MOOD_PING, MOOD_FLOW, MOOD_HAPPY,
 MOOD_SLEEP, MOOD_READY
};
static EXT U bot_xp_for(U lv){
 static const H req[10]={0,40,100,190,310,460,650,880,1160,1500};
 if(lv<=1)return 0;
 if(lv<=10)return req[lv-1];
 return 1500u+(lv-10u)*400u;
}
static EXT U bot_level(U xp){
 U lv=1;
 while(lv<99&&xp>=bot_xp_for(lv+1))lv++;
 return lv;
}
static EXT U bot_rank(U lv){
 if(lv<3)return 0;
 if(lv<5)return 1;
 if(lv<7)return 2;
 if(lv<10)return 3;
 if(lv<15)return 4;
 return 5;
}
static EXT U bot_badge_count(void){
 U m=X.botBadges,n=0;
 for(U i=0;i<8;i++)if(m&(1u<<i))n++;
 return n;
}
static EXT void bot_inc16(volatile H *p){if(*p<65535u)(*p)++;}
static EXT void bot_add_xp(U add){
 U left=999999u-X.botXp;
 if(add>left)add=left;
 X.botXp+=add;
 U sleft=65535u-X.botShiftXp;
 X.botShiftXp+=(add>sleft?sleft:add);
}
static EXT void bot_ev(U kind,U extra){
 if(X.botOff)return;
 if(!X.botEnergy)X.botEnergy=75;
 U oldLv=bot_level(X.botXp),before=X.botBadges,after=before,xp=0,mood=1;
 switch(kind){
 case BOT_CABLE_OK:    xp=8;  bot_inc16(&X.botCables); break;
 case BOT_CABLE_FAULT: xp=10; bot_inc16(&X.botCables); bot_inc16(&X.botFaults); mood=2; break;
 case BOT_WIGGLE_STEP: xp=4;  bot_inc16(&X.botCables); if(extra>=20)after|=16; break;
 case BOT_WIGGLE_FAULT:xp=12; bot_inc16(&X.botFaults); after|=16; mood=2; break;
 case BOT_QC:          xp=6;  bot_inc16(&X.botCables); break;
 case BOT_SCAN:        xp=5;  bot_inc16(&X.botScans); break;
 case BOT_FLASH:       xp=6;  bot_inc16(&X.botScans); bot_inc16(&X.botLinks); break;
 case BOT_DIAG: {
  U meters=extra&0x7fffu,spread=(extra>>15)&1u;
  xp=spread?12:8;
  bot_inc16(&X.botDiags);
  if(meters){U room=999999u-X.botMeters;X.botMeters+=meters>room?room:meters;}
  if(spread){bot_inc16(&X.botFaults);mood=2;}
  break;
 }
 case BOT_POE:         xp=8;  bot_inc16(&X.botPoe); break;
 case BOT_POE_DIP:     xp=12; bot_inc16(&X.botFaults); mood=2; break;
 case BOT_LINK:
  bot_inc16(&X.botLinks);
  if(extra>=1000){xp=12;bot_inc16(&X.botGigs);}else xp=6;
  break;
 case BOT_LINK_FAULT:  xp=10; bot_inc16(&X.botFaults); mood=2; break;
 case BOT_TEMP:        xp=3;  break;
 default: return;
 }
 bot_add_xp(xp);
 if(X.botShift<255)X.botShift++;
 if(X.botCables>=1)after|=1;
 if(X.botFaults>=5)after|=2;
 if(X.botGigs>=1)after|=4;
 if(X.botPoe>=1)after|=8;
 if(X.botMeters>=1000)after|=32;
 if(X.botScans>=5)after|=64;
 U total=(U)X.botCables+X.botDiags+X.botPoe+X.botLinks+X.botScans;
 if(X.botShift>=10||total>=50)after|=128;
 U gained=after&~before;
 X.botBadges=after;
 if(gained){
  for(U i=0;i<8;i++)if(gained&(1u<<i))bot_add_xp(20);
  mood=3;
 }
 if(bot_level(X.botXp)>oldLv)mood=3;
 X.botMood=mood;
 X.botEv=kind;
 X.botAct=ticks;
 U boost=mood==3?12:6;
 X.botEnergy=X.botEnergy+boost>100?100:X.botEnergy+boost;
}
static EXT U bot_energy_now(void){
 if(X.botOff)return 0;
 U e=X.botEnergy?X.botEnergy:75;
 if(F(0x7bc8)()&1)return 100;
 if(S.batSeen&&S.gauge<=20&&e>35)e=35;
 U idle=ticks-X.botAct;
 if(idle>300000u){
  U drop=(idle-300000u)/120000u;
  if(drop>25)drop=25;
  e=e>50+drop?e-drop:(e>50?50:e);
 }
 return e;
}
static EXT U bot_mood_now(void){
 if(X.botOff)return MOOD_OFF;
 if(F(0x7bc8)()&1)return MOOD_CHARGE;
 if(S.batSeen&&S.gauge<=20)return MOOD_LOWBAT;
 if(X.therm&&X.therm>=86)return MOOD_HOT;
 if(X.therm&&X.therm<=51)return MOOD_COLD;
 U age=ticks-X.botAct;
 if(X.botMood==3&&age<60000u)return MOOD_LEVELUP;
 if(X.botMood==2&&age<45000u)return MOOD_ALERT;
 if(X.botMood==4&&age<15000u)return MOOD_PING;
 if(X.botShift>=3&&age<180000u)return MOOD_FLOW;
 if(X.botMood==1&&age<45000u)return MOOD_HAPPY;
 if(ticks>=300000u&&age>300000u)return MOOD_SLEEP;
 return MOOD_READY;
}
static EXT U bot_eye_color(U mood){
 if(mood==MOOD_OFF||mood==MOOD_SLEEP)return 0x6b6d;
 if(mood==MOOD_LOWBAT||mood==MOOD_HOT)return RED;
 if(mood==MOOD_ALERT)return 0xfd20;
 if(mood==MOOD_LEVELUP)return 0xffe0;
 if(mood==MOOD_CHARGE||mood==MOOD_HAPPY||mood==MOOD_FLOW)return GREEN;
 if(mood==MOOD_COLD)return 0x5eff;
 return X.theme?ACCENT:0x07ff;
}
// Compact 24x24 robot-tester head used in System menu and AAP Radar HUD.
static EXT void bot_mini(int x,int y,U bg){
 U mood=bot_mood_now(),eye=bot_eye_color(mood);
 U body=X.theme?0x2187:0x4a8c,hi=X.theme?0x430d:0x7392,visor=0x0842;
 box(x,y,24,24,bg);
 // Antenna
 box(x+11,y+1,2,4,hi);
 box(x+10,y,4,2,eye);
 // Head chassis + side bolts
 box(x+3,y+6,18,15,body);
 box(x+5,y+5,14,1,hi);
 box(x+5,y+21,14,1,0x18e3);
 box(x+1,y+10,2,6,hi);
 box(x+21,y+10,2,6,hi);
 // Recessed LCD visor
 box(x+5,y+8,14,10,visor);
 // Expressive eyes
 if(mood==MOOD_OFF||mood==MOOD_SLEEP){
  box(x+7,y+13,4,1,eye);box(x+13,y+13,4,1,eye);
 }else if(mood==MOOD_HAPPY||mood==MOOD_FLOW||mood==MOOD_PING||mood==MOOD_LEVELUP){
  box(x+7,y+12,1,2,eye);box(x+8,y+11,2,1,eye);box(x+10,y+12,1,2,eye);
  box(x+13,y+12,1,2,eye);box(x+14,y+11,2,1,eye);box(x+16,y+12,1,2,eye);
 }else if(mood==MOOD_ALERT){
  box(x+7,y+11,2,1,eye);box(x+9,y+12,2,2,eye);
  box(x+15,y+11,2,1,eye);box(x+13,y+12,2,2,eye);
 }else if(mood==MOOD_LOWBAT){
  box(x+7,y+13,4,2,eye);box(x+13,y+13,4,2,eye);
 }else{
  box(x+7,y+11,3,4,eye);box(x+14,y+11,3,4,eye);
  box(x+8,y+11,1,1,FG);box(x+15,y+11,1,1,FG);
 }
 // Mouth / status LED
 box(x+9,y+16,6,1,mood==MOOD_LOWBAT||mood==MOOD_HOT?RED:eye);
}
// Micro 10x9 robot head for AAP Vector top strip (y=26..34).
static EXT void bot_micro(int x,int y){
 U mood=bot_mood_now(),eye=bot_eye_color(mood);
 box(x+4,y,2,1,eye);
 box(x+1,y+2,8,6,0x2187);
 box(x,y+4,1,2,0x430d);box(x+9,y+4,1,2,0x430d);
 box(x+2,y+3,6,4,0x0842);
 box(x+3,y+4,2,2,eye);box(x+6,y+4,2,2,eye);
}
// Full 72x74 animated Engineer-Robot-Tester portrait inside (ox, oy).
static EXT void bot_draw(int ox,int oy,U mood,U rank,U frame){
 U bg=X.theme==1?0x0884:X.theme==2?0x0042:0x18e4;
 U border=X.theme?FRAME:BORDER;
 U eye=bot_eye_color(mood);
 U body=X.theme?0x29a8:0x4a8c,dark=X.theme?0x18c4:0x31a7,hi=X.theme?0x534f:0x7bcf;
 U visor=0x0842,gold=0xfd40,crimp=0xfc20;
 int bob=(mood==MOOD_SLEEP||mood==MOOD_OFF)?0:(int)(frame&1);
 int x=ox+36,y=oy+37+bob;
 box(ox,oy,72,74,bg);
 box(ox,oy,72,1,border);box(ox,oy+73,72,1,border);
 box(ox,oy,1,74,border);box(ox+71,oy,1,74,border);
 // Subtle corner ticks inside portrait frame
 box(ox+2,oy+2,5,1,eye);box(ox+2,oy+2,1,5,eye);
 box(ox+65,oy+2,5,1,eye);box(ox+69,oy+2,1,5,eye);
 // Rank 5 aura pixels
 if(rank>=5&&(frame&1)){
  box(ox+6,oy+14,2,2,gold);box(ox+64,oy+12,2,2,gold);
  box(ox+8,oy+56,2,2,eye);box(ox+62,oy+58,2,2,eye);
 }
 // Antenna assembly (evolves with rank)
 U tip=(frame&1)?eye:FG;
 if(rank>=4){
  box(x-9,y-33,18,2,gold);
  box(x-10,y-30,2,5,hi);box(x+8,y-30,2,5,hi);
  box(x-11,y-33,3,3,tip);box(x+8,y-33,3,3,tip);
 }else if(rank>=2){
  box(x-8,y-30,2,6,hi);box(x+6,y-30,2,6,hi);
  box(x-9,y-33,4,3,tip);box(x+5,y-33,4,3,tip);
 }else{
  box(x-1,y-31,2,7,hi);
  box(x-2,y-34,4,3,tip);
 }
 // Head chassis (36x24)
 box(x-18,y-24,36,24,body);
 box(x-16,y-25,32,1,hi);
 box(x-16,y,32,1,dark);
 box(x-17,y-23,34,2,hi);
 // Side ear bolts / probe jacks
 box(x-21,y-18,3,10,hi);box(x-20,y-16,1,6,dark);
 box(x+18,y-18,3,10,hi);box(x+19,y-16,1,6,dark);
 // Recessed LCD visor (30x16)
 box(x-15,y-20,30,16,0x0000);
 box(x-14,y-19,28,14,visor);
 // Visor eyes by mood + blink on idle frame 7
 int blink=(mood==MOOD_READY&&((frame&7)==7));
 if(mood==MOOD_OFF||mood==MOOD_SLEEP||blink){
  box(x-11,y-12,8,2,eye);box(x+3,y-12,8,2,eye);
 }else if(mood==MOOD_HAPPY||mood==MOOD_FLOW||mood==MOOD_PING){
  box(x-11,y-12,2,3,eye);box(x-9,y-14,4,2,eye);box(x-5,y-12,2,3,eye);
  box(x+3,y-12,2,3,eye);box(x+5,y-14,4,2,eye);box(x+9,y-12,2,3,eye);
  box(x-5,y-8,10,2,eye);
 }else if(mood==MOOD_LEVELUP){
  box(x-8,y-16,2,8,eye);box(x-11,y-13,8,2,eye);
  box(x+6,y-16,2,8,eye);box(x+3,y-13,8,2,eye);
  box(x-5,y-7,10,2,gold);
 }else if(mood==MOOD_ALERT){
  box(x-11,y-15,4,2,eye);box(x-7,y-13,4,3,eye);
  box(x+7,y-15,4,2,eye);box(x+3,y-13,4,3,eye);
  box(x-4,y-8,8,2,crimp);
 }else if(mood==MOOD_CHARGE){
  // Glowing charging bolt eyes + charge bar
  box(x-9,y-16,4,2,eye);box(x-10,y-14,5,2,eye);box(x-8,y-12,3,3,eye);
  box(x+5,y-16,4,2,eye);box(x+4,y-14,5,2,eye);box(x+6,y-12,3,3,eye);
  U bars=1+(frame%4);
  for(U i=0;i<bars;i++)box(x-10+i*5,y-8,4,2,GREEN);
 }else if(mood==MOOD_LOWBAT){
  box(x-11,y-11,8,3,RED);box(x+3,y-11,8,3,RED);
  box(x-4,y-7,8,1,RED);
 }else if(mood==MOOD_HOT){
  box(x-11,y-14,8,2,RED);box(x-11,y-11,8,2,crimp);
  box(x+3,y-14,8,2,RED);box(x+3,y-11,8,2,crimp);
  box(x-3,y-8,6,2,RED);
 }else{
  box(x-10,y-16,6,7,eye);box(x+4,y-16,6,7,eye);
  box(x-9,y-15,2,2,FG);box(x+5,y-15,2,2,FG);
  box(x-4,y-8,8,1,eye);
 }
 // Neck
 box(x-6,y+1,12,3,dark);
 // Torso (32x22) — styled like miniature rugged LPM-10A body with RJ45 port on chest
 box(x-16,y+4,32,22,body);
 box(x-15,y+5,30,1,hi);
 box(x-16,y+25,32,1,dark);
 // Chest RJ45 8P8C jack emblem
 box(x-8,y+8,16,11,0x0000);
 box(x-6,y+10,12,7,visor);
 for(int i=0;i<4;i++)box(x-5+i*3,y+10,2,3,gold);
 // Chest link LED
 box(x+10,y+9,3,3,(frame&1)?GREEN:eye);
 // Rank >= 1 utility belt
 if(rank>=1){
  box(x-16,y+21,32,3,dark);
  box(x-4,y+20,8,5,gold);
  box(x-2,y+21,4,3,0x0000);
 }
 // Left arm + optional Probe Wand (Rank >= 3)
 int armLift=(mood==MOOD_HAPPY||mood==MOOD_LEVELUP||mood==MOOD_PING)?-3:0;
 box(x-22,y+6,6,14,dark);box(x-21,y+7,4,12,body);
 if(rank>=3){
  // Signal Probe / Tone Wand in left hand
  box(x-26,y+2+armLift,4,16,hi);
  box(x-25,y-2+armLift,2,4,eye);
 }
 // Right arm + optional Crimper / RJ45 tool (Rank >= 2)
 box(x+16,y+6+armLift,6,14,dark);box(x+17,y+7+armLift,4,12,body);
 if(rank>=2){
  // Mini Crimper jaws in right hand
  box(x+22,y+4+armLift,4,11,crimp);
  box(x+21,y+2+armLift,6,3,hi);
  box(x+23,y+15+armLift,3,5,crimp);
 }
 // Legs / boots
 box(x-12,y+26,9,7,dark);box(x-11,y+27,7,4,body);box(x-13,y+31,10,2,hi);
 box(x+3,y+26,9,7,dark);box(x+4,y+27,7,4,body);box(x+3,y+31,10,2,hi);
 // Ambient mood particles (top-right inside portrait frame)
 if(mood==MOOD_SLEEP||mood==MOOD_OFF){
  int dy=(frame&1)?-2:0;
  box(ox+56,oy+10+dy,5,1,eye);box(ox+58,oy+11+dy,2,1,eye);box(ox+56,oy+12+dy,5,1,eye);
  box(ox+62,oy+5+dy,6,1,FG);box(ox+64,oy+6+dy,2,2,FG);box(ox+62,oy+8+dy,6,1,FG);
 }else if(mood==MOOD_ALERT){
  box(ox+61,oy+8,3,7,crimp);box(ox+61,oy+17,3,3,crimp);
 }else if(mood==MOOD_HOT){
  int dx=(frame&1)?1:0;
  box(ox+58+dx,oy+8,2,5,0x5eff);box(ox+57+dx,oy+12,4,2,0x5eff);
 }else if(mood==MOOD_COLD){
  box(ox+60,oy+8,1,7,0x5eff);box(ox+57,oy+11,7,1,0x5eff);
 }else if(mood==MOOD_LEVELUP||mood==MOOD_PING){
  box(ox+59,oy+7,1,7,gold);box(ox+56,oy+10,7,1,gold);
 }
}
static EXT const char *bot_rank_name(U rank){
 static const char *const en[6]={"Trainee","Crimper","Installer","SCS Tech","Link Pro","Net Arch"};
 static const char *const ru[6]={"Стажёр","Обжимщик","Монтажник","Инженер СКС","Мастер линков","Архитектор"};
 return S.ru?ru[rank%6]:en[rank%6];
}
static EXT const char *bot_mood_name(U mood){
 static const char *const en[12]={
  "Paused","Charging","Low bat!","Running hot","Chilly","Level up!",
  "Fault hit!","Hi-five!","In flow!","Nice job!","Snoozing","Ready"
 };
 static const char *const ru[12]={
  "На паузе","На зарядке","Разряжен!","Горячо!","Прохладно","Новый ур.!",
  "Сбой найден","Привет!","В потоке!","Отлично!","Дремлю...","Готов"
 };
 return S.ru?ru[mood%12]:en[mood%12];
}
static EXT const char *bot_speech(U mood){
 if(mood==MOOD_OFF)return L("Enable in AAP Settings","Включи в Опциях AAP");
 if(mood==MOOD_CHARGE)return L("Charging... full power!","Зарядка... коплю силы!");
 if(mood==MOOD_LOWBAT)return L("Charge me soon, boss!","Нужна зарядка, шеф!");
 if(mood==MOOD_HOT)return L("MCU warm! Cooling down","МК горячий! Остываю...");
 if(mood==MOOD_COLD)return L("Cold site, stay sharp!","Холодно, но держимся!");
 if(mood==MOOD_LEVELUP)return L("Rank up! Great shift!","Уровень вырос! Супер!");
 if(mood==MOOD_PING){
  static const char *const pe[4]={"8P8C ready to crimp!","All ports standing by!","Let's trace a line!","Zero drops today!"};
  static const char *const pr[4]={"Кримпер наготове!","Все порты в строю!","Погнали на трассу!","Без обрывов сегодня!"};
  return S.ru?pr[X.botAnim&3]:pe[X.botAnim&3];
 }
 if(mood==MOOD_SLEEP)return L("Waiting for a cable...","Жду кабель в работу...");
 switch(X.botEv){
 case BOT_CABLE_OK:    return L("Wiremap clean! +8 XP","Обжим чистый! +8 XP");
 case BOT_CABLE_FAULT: return L("Defect caught! +10 XP","Дефект пойман! +10 XP");
 case BOT_WIGGLE_STEP: return L("Wiggle steady! +4 XP","Контакт ровный! +4 XP");
 case BOT_WIGGLE_FAULT:return L("Glitch nailed! +12 XP","Сбой в Wiggle! +12 XP");
 case BOT_QC:          return L("QC checked! +6 XP","Обжим проверен! +6 XP");
 case BOT_SCAN:        return L("Line traced! +5 XP","Трасса в работе! +5 XP");
 case BOT_FLASH:       return L("Switch port hit! +6 XP","Порт найден! +6 XP");
 case BOT_DIAG:        return L("Line measured! +XP","Линия промерена! +XP");
 case BOT_POE:         return L("PoE detected! +8 XP","PoE обнаружен! +8 XP");
 case BOT_POE_DIP:     return L("PoE sag caught! +12 XP","Провал PoE! +12 XP");
 case BOT_LINK:        return L("Link active! Great!","Линк поднят! Отлично!");
 case BOT_LINK_FAULT:  return L("Link fault logged! +10","Сбой линка пойман! +10");
 case BOT_TEMP:        return L("MCU temp checked! +3","Темп. МК замерена! +3");
 default:              return L("Run any tool for XP!","Запусти любой тест!");
 }
}
static EXT void bot_bar(int x,int y,int w,int h,U pct,U fill){
 U edge=X.theme?FRAME:BORDER,back=X.theme?0x0842:PANEL;
 box(x,y,w,h,edge);
 box(x+1,y+1,w-2,h-2,back);
 if(pct>100)pct=100;
 int fw=(int)((U)(w-4)*pct/100u);
 if(fw>0)box(x+2,y+2,fw,h-4,fill);
}
static EXT void bot_page_main(void){
 U lv=bot_level(X.botXp),rank=bot_rank(lv),mood=bot_mood_now();
 U cur=bot_xp_for(lv),next=bot_xp_for(lv+1);
 U span=next>cur?next-cur:1,have=X.botXp>=cur?X.botXp-cur:0;
 U pct=lv>=99?100:(have*100u)/span;
 U energy=bot_energy_now(),eye=bot_eye_color(mood);
 sheet(L("Field Bot  1/3","Напарник  1/3"));
 bot_draw(14,58,mood,rank,X.botAnim);
 // Right column beside robot (x=94..222)
 char lbuf[12];F(0x138c)(lbuf,"LV %d",(int)lv);
 t(94,60,lbuf,YEL);
 char bbuf[8];F(0x138c)(bbuf,"%d/8",(int)bot_badge_count());
 t(186,60,bbuf,BLUE);
 t(94,80,bot_rank_name(rank),FG);
 t(94,100,bot_mood_name(mood),eye);
 t(94,120,"E",GRAY);
 bot_bar(106,123,114,10,energy,energy>50?GREEN:energy>25?0xfd20:RED);
 // Speech / reaction bubble (y=140..165)
 U sbg=X.theme==1?HINT_BG:PANEL;
 panel(14,140,208,26,sbg,X.theme?FRAME:BORDER);
 txt(20,145,bot_speech(mood),mood==MOOD_ALERT||mood==MOOD_LOWBAT?0xfd20:FG,sbg);
 // XP progress section (y=173..205)
 char xbuf[24];
 if(lv>=99)F(0x138c)(xbuf,"XP %d MAX",(int)X.botXp);
 else F(0x138c)(xbuf,"XP %d / %d",(int)X.botXp,(int)next);
 t(14,173,xbuf,BLUE);
 char pbuf[6];F(0x138c)(pbuf,"%d%%",(int)pct);
 t(186,173,pbuf,GRAY);
 bot_bar(14,193,208,11,pct,X.theme?ACCENT:GREEN);
 // Compact shift & career overview (y=212..276)
 t(14,213,L("Shift","Смена"),GRAY);
 char sh[20];F(0x138c)(sh,"%d (+%d XP)",(int)X.botShift,(int)X.botShiftXp);
 t(86,213,sh,GREEN);
 t(14,235,L("Tests","Тесты"),GRAY);
 U total=(U)X.botCables+X.botDiags+X.botPoe+X.botLinks+X.botScans;
 num(72,235,total,FG);
 t(126,235,L("Faults","Сбои"),GRAY);
 num(184,235,X.botFaults,X.botFaults?0xfd20:FG);
 t(14,257,L("Cable m","Метры"),GRAY);
 num(78,257,X.botMeters,FG);
 t(138,257,"1G",GRAY);
 num(166,257,X.botGigs,X.botGigs?GREEN:FG);
 foot(X.botOff?L("[M] Enable  [Power] Back","[M] Вкл.   [Power] Назад"):
               L("[<>] Stats    [M] Hi-5","[<>] Стат.  [M] Привет"));
}
static EXT void bot_page_stats(void){
 sheet(L("Bot Stats  2/3","Статистика 2/3"));
 row(0,L("Cable & QC","Кабель и обжим"),X.botCables);
 row(1,L("Faults caught","Найдено сбоев"),X.botFaults);
 row(2,L("Length diag","Замеры длины"),X.botDiags);
 row(3,L("Total meters","Промерено, м"),X.botMeters);
 row(4,L("PoE checks","Тесты PoE"),X.botPoe);
 row(5,L("Links UP","Поднято линков"),X.botLinks);
 row(6,L("Gigabit 1G","Гигабит 1G"),X.botGigs);
 row(7,L("Scan & Flash","Поиск и порт"),X.botScans);
 t(14,253,L("Total XP","Всего XP"),BLUE);num(139,253,X.botXp,YEL);
 foot(L("[<>] Badges [Power] Back","[<>] Значки [Power] Назад"));
}
static EXT void bot_page_badges(void){
 static const char *const en[8]={
  "First Crimp","Fault Hunter","First Gigabit","PoE Hunter",
  "Wiggle Pro","1 km Club","Line Tracer","Shift Hero"
 };
 static const char *const ru[8]={
  "Первый обжим","Охотник сбоев","Первый 1G","Заряд PoE",
  "Плавающий","Клуб 1 км","Следопыт","Герой смены"
 };
 static const char *const goalEn[8]={"1+","5+","1G","PoE","Wig","1km","5+","10+"};
 static const char *const goalRu[8]={"1+","5+","1G","PoE","RX","1км","5+","10+"};
 sheet(L("Badges  3/3","Достижения 3/3"));
 for(U i=0;i<8;i++){
  int y=60+(int)i*23;
  U got=(X.botBadges>>i)&1u;
  // Mini 10x10 medal icon
  box(14,y+3,10,10,got?(X.theme?ACCENT:0xfd40):BORDER);
  box(16,y+5,6,6,got?0xffe0:BG);
  if(got)box(18,y+7,2,2,0x0000);
  t(30,y,S.ru?ru[i]:en[i],got?FG:GRAY);
  t(186,y,got?"OK":(S.ru?goalRu[i]:goalEn[i]),got?GREEN:GRAY);
 }
 if(X.botConfirm){
  t(14,250,L("[M] CONFIRM WIPE ALL?","[M] СБРОСИТЬ ПРОГРЕСС?"),RED);
  foot(L("[M] Wipe    [<>] Cancel","[M] Сброс   [<>] Отмена"));
 }else{
  char ub[20];
  F(0x138c)(ub,S.ru?"Открыто: %d / 8":"Unlocked: %d / 8",(int)bot_badge_count());
  t(14,250,ub,BLUE);
  foot(L("[<>] Bot  Hold [M] Reset","[<>] Робот Долго [M] Сбр"));
 }
}
static EXT void bot_page(void){
 U p=X.botPage&3u;
 if(p==1)bot_page_stats();
 else if(p==2)bot_page_badges();
 else bot_page_main();
}
static EXT void bot_tick(void){
 if(mode!=2||S.screen!=BOT||(X.botPage&3u)!=0)return;
 X.botAnim++;
 U lv=bot_level(X.botXp);
 bot_draw(14,58,bot_mood_now(),bot_rank(lv),X.botAnim);
}
static EXT void bot_reset_all(void){
 X.botXp=0;X.botMeters=0;X.botAct=ticks;
 X.botCables=X.botFaults=X.botDiags=X.botPoe=0;
 X.botLinks=X.botGigs=X.botScans=X.botShiftXp=0;
 X.botBadges=0;X.botMood=0;X.botEnergy=75;X.botShift=0;
 X.botEv=0;X.botConfirm=0;
}
static EXT void bot_key(int k){
 U p=X.botPage&3u;
 if(k==1||k==5){
  X.botConfirm=0;
  X.botPage=(X.botPage&0x80u)|((p+(k==1?1u:2u))%3u);
  bot_page();return;
 }
 if(k==4){
  if(X.botOff){
   X.botOff=0;X.botEnergy=75;X.botMood=4;X.botAct=ticks;
   bot_page();return;
  }
  if(p==0){
   X.botMood=4;X.botAct=ticks;X.botAnim++;
   if(!X.botEnergy)X.botEnergy=75;
   if(X.botEnergy<100)X.botEnergy+=2;
   if(X.botEnergy>100)X.botEnergy=100;
   bot_page();return;
  }
  if(p==2&&X.botConfirm){
   bot_reset_all();
   bot_page();return;
  }
 }
 if(k==2||k==3){
  if(X.botConfirm){X.botConfirm=0;bot_page();}
 }
}
static EXT void bot_hold_m(void){
 if(mode!=2||S.screen!=BOT||(X.botPage&3u)!=2)return;
 X.botConfirm^=1;
 bot_page();
}
