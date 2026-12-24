"""Unicorn verification of TX 018 Field Bot companion: tools, moods, UI, settings, Flash persistence."""
from xt012 import *

def verify(a,c,w,g,call,d,p,dr):
 c.mem_map(0x40010000,4096)
 w(0x20002c48+0xa4,1)
 saving(a,c,w,g,call,d,p,dr)
 # 1. Open Field Bot from System menu (row 3) and inspect all 3 pages in EN
 home(11)(a,c,w,g,call,d,p,dr)
 p(4);assert g(MEM+72)==1
 p(3);assert get(c).system==3
 snap(a,'bot18_system_stock')
 p(4);assert g(MEM+72)==9 and (get(c).botPage&3)==0
 snap(a,'bot18_main_en')
 p(4);assert get(c).botMood==4 and get(c).botAnim==1
 d(4);dr();assert get(c).botAnim==2
 p(1);assert (get(c).botPage&3)==1;snap(a,'bot18_stats_en')
 p(1);assert (get(c).botPage&3)==2;snap(a,'bot18_badges_en')
 p(0);assert g(MEM+72)==1
 p(0);assert g(MEM+72)==0 and g(MODE)==2

 # 2. Quick-open from Home via Hold [Up] -> returns straight to Home on Power
 p(3,6);assert g(MEM+72)==9 and (get(c).botPage&0x80)==0x80
 p(0);assert g(MEM+72)==0 and g(MODE)==2

 # 3. Real tool hooks -> XP, counters, badges
 # 3a. Cable Test PASS (+8 XP, badge 0 First Crimp -> +20 XP bonus = 28 XP)
 home(1)(a,c,w,g,call,d,p,dr);p(4);wire(1)(a,c,w,g,call,d,p,dr)
 st=get(c)
 assert st.botCables==1 and st.botBadges&1 and st.botXp==28 and st.botEv==1,st.botXp
 # 3b. Cable Test FAULT (+10 XP -> 38 XP, faults=1)
 wire(1,'dup')(a,c,w,g,call,d,p,dr)
 st=get(c)
 assert st.botCables==2 and st.botFaults==1 and st.botXp==38 and st.botEv==2
 # 3c. Wiggle RX intermittent fault (+12 XP + badge 4 Wiggle Pro +20 XP -> 70 XP, Lv 2!)
 def feed(err=-1):
  for j,v in enumerate([1655,1975,2319,2607,2935,3183,3391,3679,4095]):
   a.adc.extend([4095 if j==err else v]*88)
 p(2);p(2);assert get(c).kind==2
 feed();p(4);feed(2);w(NOW,2000,4);d(4);dr();p(4)
 st=get(c)
 assert st.botBadges&16 and st.botFaults==2 and st.botXp==70 and st.botMood==3
 p(0)

 # 3d. QC Test XT passive finish (+6 XP -> 76 XP)
 home(2)(a,c,w,g,call,d,p,dr);p(4);assert g(MODE)==8
 w(0x20000220,3);d(4);dr()
 assert get(c).botCables==3 and get(c).botXp==76
 d(4);dr();assert get(c).botCables==3  # no double count while result stays latched
 w(0x20000220,0);d(4);dr();p(0)

 # 3e. Scan >= 10s trace (+5 XP -> 81 XP)
 home(0)(a,c,w,g,call,d,p,dr);p(4);assert g(MODE)==5
 w(NOW,10000,4);p(4);assert g(SCAN)==1
 w(NOW,22000,4);p(0);assert g(SCAN)==0
 assert get(c).botScans==1 and get(c).botXp==81
 p(0)

 # 3f. Flash port link confirmed (+6 XP -> 87 XP)
 home(3)(a,c,w,g,call,d,p,dr);p(4);assert g(MODE)==6
 w(NET+1,2);d(31);dr()
 w(NOW,30000,4);a.hw['gpio']=1;call('net_tick');dr()
 assert get(c).botScans==2 and get(c).botLinks==1 and get(c).botXp==87
 p(0)

 # 3g. Cable Diag 4-run with spread fault (+12 XP -> 99 XP, meters += 20, faults=3)
 home(5)(a,c,w,g,call,d,p,dr);p(4)
 a.hw['runs']=[(1980,2000,840,2050)]*4;p(4);call('measure');dr()
 st=get(c)
 assert st.botDiags==1 and st.botMeters==20 and st.botFaults==3 and st.botXp==99
 p(0)

 # 3h. PoE detection (+8 + badge 3 +20 = +28 -> 127 XP) + PoE dip (+12 -> 139 XP, faults=4)
 home(6)(a,c,w,g,call,d,p,dr);p(4);assert g(MODE)==10
 poe_pending=[]
 def poe_send(u,ip,z,t):
  poe_pending.append(u.reg_read(R0));u.reg_write(R0,1);u.reg_write(PC,u.reg_read(LR))
 h_poe=c.hook_add(u.UC_HOOK_CODE,poe_send,begin=BIAS+0xb07c,end=BIAS+0xb07c)
 for i,(adc,pins) in enumerate([(0,192),(560,192),(560,192)]+[(1500,64)]*15+[(1300,64)]*3+[(1500,64)]*10):
  w(NOW,40000+i*5,4);a.adc.extend([100+adc,100,100,100]*4);w(0x40010808,pins,4)
  w(0x20018040,1);call(0xb168,0x20018040)
  while poe_pending:
   poe_pending.pop(0)
   w(0x20018040,2);call(0xb168,0x20018040)
  a.adc.clear();dr()
 c.hook_del(h_poe)
 st=get(c)
 assert st.botPoe==1 and (st.botBadges&8) and st.botFaults==4 and st.botXp==139,(st.botPoe,st.botBadges,st.botFaults,st.botXp)
 p(0)

 # 3i. Link Monitor Gigabit 1000M UP (+12 + badge 2 +20 + badge 7 Shift Hero (10th test) +20 = +52 -> 191 XP)
 #     + Link Drop (+10 + badge 1 Fault Hunter 5+ +20 = +30 -> 221 XP)
 home(9)(a,c,w,g,call,d,p,dr);p(4)
 call('net_tick')
 w(NOW,50000,4);a.reg.update({0:0x1000,1:0x24,4:0x1e1,5:0x1e1,9:512,10:0x3800,14:6,17:0xbc40,21:0})
 call('net_tick');dr()
 st=get(c)
 assert st.botGigs==1 and st.botLinks==2 and (st.botBadges&4) and (st.botBadges&128) and st.botXp==191,(st.botGigs,st.botLinks,st.botBadges,st.botXp)
 w(NOW,51000,4);a.reg[17]=0;call('net_tick');dr()
 st=get(c)
 assert st.botFaults==5 and (st.botBadges&2) and st.botXp==221,(st.botFaults,st.botBadges,st.botXp)
 p(0)

 # 4. AAP Settings row 7 toggle OFF -> strict no-op for tool events
 home(11)(a,c,w,g,call,d,p,dr);p(4)
 while get(c).system!=2:p(2)
 p(4);assert g(MEM+72)==6
 p(3);assert g(MEM+78)==7  # Field Bot row
 w(MEM+74,1);setx(w,'theme',1);p(2);p(3);snap(a,'bot18_settings_ru')
 p(4);assert get(c).botOff==1
 xp_before=get(c).botXp
 p(0);p(0)
 # Radar Home HUD hides mini-bot when botOff==1
 snap(a,'bot18_radar_home_off')
 # Verify Cable Test does not add XP while botOff==1 (theme==1 uses vertical list navigation)
 while g(MEM+73)!=1:p(2)
 p(4);wire(1)(a,c,w,g,call,d,p,dr)
 assert get(c).botXp==xp_before
 p(0)

 # 5. Flash persistence round-trip (0x71ac -> wipe RAM -> 0x6f7c) + 256 single-bit corruption checks
 saved_state=(get(c).botXp,get(c).botMeters,get(c).botCables,get(c).botFaults,
              get(c).botDiags,get(c).botPoe,get(c).botLinks,get(c).botGigs,
              get(c).botScans,get(c).botBadges,get(c).botOff)
 call(0x71ac)
 def clear_bot():
  for k,n in [('botXp',4),('botMeters',4),('botCables',2),('botFaults',2),
              ('botDiags',2),('botPoe',2),('botLinks',2),('botGigs',2),
              ('botScans',2),('botBadges',1),('botOff',1)]:
   setx(w,k,0,n)
 clear_bot()
 call(0x6f7c)
 loaded_state=(get(c).botXp,get(c).botMeters,get(c).botCables,get(c).botFaults,
               get(c).botDiags,get(c).botPoe,get(c).botLinks,get(c).botGigs,
               get(c).botScans,get(c).botBadges,get(c).botOff)
 assert loaded_state==saved_state,(loaded_state,saved_state)
 # Single-bit corruption rejection across all 8 words (256 bits) at 0x0807f900
 raw_words=[g(0x807f900+4*i,4) for i in range(8)]
 for wi in range(8):
  for bit in range(32):
   clear_bot()
   w(0x807f900+4*wi,raw_words[wi]^(1<<bit),4)
   call('read_settings',0x20002c48,0x807f800,200)
   assert get(c).botXp==0 and get(c).botBadges==0,(wi,bit)
   w(0x807f900+4*wi,raw_words[wi],4)
 clear_bot();call('read_settings',0x20002c48,0x807f800,200)
 assert get(c).botXp==saved_state[0] and get(c).botOff==1

 # 6. Open Field Bot while OFF, wake with [M], inspect RU + Radar + Vector + Rank 5 visuals
 p(3,6);assert g(MEM+72)==9 and get(c).botOff==1
 snap(a,'bot18_off_ru')
 p(4);assert get(c).botOff==0
 snap(a,'bot18_radar_ru')
 p(1);snap(a,'bot18_stats_ru')
 p(1);snap(a,'bot18_badges_ru')
 p(0)
 # Radar Home HUD with mini-bot visible
 snap(a,'bot18_radar_home_on')
 # System menu in Radar theme with 4th Field Bot row
 while g(MEM+73)!=11:p(3)
 p(4)
 while get(c).system!=3:p(2)
 snap(a,'bot18_system_radar');p(0)
 # Vector theme + Rank 5 Net Arch + all 8 badges + Charging mood
 setx(w,'theme',2);w(MEM+74,0);d(2);snap(a,'bot18_vector_home_on')
 setx(w,'botXp',3600,4);setx(w,'botMeters',1250,4);setx(w,'botBadges',255,1)
 setx(w,'botMood',3,1);setx(w,'botAct',g(NOW,4),4)
 p(3,6);snap(a,'bot18_rank5_vector')
 # Check telemetry moods: Charging, Low Battery, Hot MCU, Cold MCU
 a.hw['input'][0x7bc8]=1;p(1);p(5);snap(a,'bot18_charging')
 a.hw['input'][0x7bc8]=0;w(MEM+143,15);w(MEM+186,1);p(1);p(5);snap(a,'bot18_lowbat')
 w(MEM+143,85);setx(w,'therm',92);p(1);p(5);snap(a,'bot18_hot')
 setx(w,'therm',45);p(1);p(5);snap(a,'bot18_cold')
 setx(w,'therm',69)

 # 7. Reset flow on Page 3/3: Hold [M] -> confirm -> cancel -> Hold [M] -> [M] wipe
 p(5);assert (get(c).botPage&3)==2
 p(4,6);assert get(c).botConfirm==1;snap(a,'bot18_reset_confirm')
 p(3);assert get(c).botConfirm==0 and get(c).botXp==3600
 p(4,6);assert get(c).botConfirm==1
 p(4);assert get(c).botConfirm==0 and get(c).botXp==0 and get(c).botBadges==0 and get(c).botMeters==0
 p(0);assert g(MEM+72)==0
 print('PASS bot018: 9 tool hooks, 8 badges, moods, 3 themes, EN/RU, OFF gate, 256-bit Flash CRC, reset',flush=True)

scene=Sim([extra,verify,end]);scene.hw['physical']=True
render(data,1,scene,battery=(3950,0,0))
(OUT/'bot018.json').write_text(json.dumps(dict(sha256=digest(data),screens=report),indent=2),'utf8')
