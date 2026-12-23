"""Run the actual temperature page against a synthetic single-shot ADC1, no hardware."""
from xt012 import *
def verify(a,c,w,g,call,d,p,dr):
 A=0x40020800; R=0x40001820; CLK=0x40021014; V30=0x1ffff7d0
 loc=x+State.store.offset
 def state():return struct.unpack('<10I3i2I',c.mem_read(loc,60))
 def tick(n=1000):
  w(NOW,(g(NOW,4)+n)&0xffffffff,4);d(4);dr()
 home(11)(a,c,w,g,call,d,p,dr)
 p(4);p(4);snap(a,'info17')
 p(1);snap(a,'battery17');p(1)
 assert get(c).infoPage==2
 tick();snap(a,'ready17')
 assert state()[13:]==(0,0)
 # ADC, V30 and debug ID were unmapped until now.
 for adr,size in [(0x40020000,8192),(0x40001000,4096),(0x1ffff000,4096),(0xe0042000,4096)]:c.mem_map(adr,size)
 def put(k,v):w(k,v,4)
 def read(k):return g(k,4)
 put(CLK,0x31001);put(V30,1638);put(0xe0042000,0x12340456)
 put(R,0x4030);put(A+8,0x1e0001);put(A+0x58,0x63);put(A+12,0x2a);put(A+0x34,0x304);put(A+0x5c,0xa0)
 regs=[A+v for v in (4,8,12,16,0x2c,0x34,0x58,0x5c)]+[CLK,R,V30]
 trace=[]; writes=[]; flags=[0x30]; raw={16:1638,18:1489}; fail=[0]
 def adc(cpu,kind,adr,size,v,_):
  if kind==u.UC_MEM_READ:
   if adr==A:put(A,flags[0])
   if adr==A+8:put(A+8,read(A+8)&~0x400000)
   return
  writes.append(adr)
  assert adr in (A,A+8,A+12,A+0x34,A+0x5c,R),hex(adr)
  if adr==A:flags[0]&=v
  if adr==A+8 and v&0x400000:
   assert v&0xd00000==0xd00000 and read(R)&1024
   assert read(A+0x5c)&7==7 and read(A+12)&0x1c0000==0x1c0000
   ch=read(A+0x34)&31
   assert ch in (16,18) and not flags[0]&2
   trace.append(ch)
   if ch!=fail[0]:
    flags[0]|=0x32
    put(A+0x4c,[0,4095,0,4095,raw[ch],raw[ch],raw[ch],raw[ch]][(len(trace)-1)%8])
 for lo,hi in [(A,A+0x7ff),(R,R+3),(CLK,CLK+3),(V30,V30+3)]:
  c.hook_add(u.UC_HOOK_MEM_READ|u.UC_HOOK_MEM_WRITE,adc,begin=lo,end=hi)
 def checked(fn):
  before=list(map(read,regs))+flags
  fn()
  assert before==list(map(read,regs))+flags,(before,list(map(read,regs)),flags)
 def start():checked(lambda:p(4))
 w(NOW,0xfffffe80,4);start()
 print('first',state(),trace,flush=True)
 assert trace==[16]*8+[18]*8 and state()[5:]==(1,1638,1489,1320,1638,285,285,285,1,0)
 snap(a,'run17_en')
 checked(lambda:tick(999));assert len(trace)==16
 raw[16]=1587
 checked(lambda:tick(1))
 assert state()[5]==2 and state()[10:13]==(385,285,385),state()
 w(MEM+74,1);setx(w,'theme',1);checked(tick);snap(a,'run17_ru')
 start();snap(a,'hold17_ru');n=len(trace);tick()
 assert state()[13]==0 and len(trace)==n
 put(R,read(R)|1024);put(A+8,0x8e0001);put(V30,65535)
 raw[16]=1638;start()
 assert state()[10]==300 and state()[5]==1
 p(5);n=len(trace);tick();assert len(trace)==n and get(c).infoPage==1
 p(1);assert state()[13]==0
 w(MEM+74,0);setx(w,'theme',2)
 for gate,addr,v in [(1,CLK,0),(2,A+8,0x1e0101),(2,A+4,0x100),(2,A+0x58,3),(2,A+8,0x1e0003),(2,A+0x2c,1<<20)]:
  saved=read(addr);put(addr,v);writes.clear();start()
  assert not writes and state()[13:]==(0,gate),state()
  put(addr,saved)
 snap(a,'config17')
 flags[0]=0x32;start();assert not writes and state()[14]==2;flags[0]=0
 for ch,ref,ts,e in [(16,1489,1638,3),(18,1489,1638,4),(0,0,1638,5),(0,4095,1638,5),(0,1489,0,6),(0,1489,4095,6),(0,1489,200,6)]:
  trace.clear();fail[0]=ch;raw.update({16:ts,18:ref});start()
  assert state()[13:]==(0,e) and state()[5]==0,state()
  n=len(trace);tick(3000);assert len(trace)==n
  if e==4:snap(a,'timeout17')
 raw[16]=1840;start();assert state()[10]<0 and state()[14]==0
 snap(a,'run17_vector')
 put(loc+20,899);checked(tick);assert state()[5]==900 and not state()[13]
 start();p(0);n=len(trace);tick();assert len(trace)==n and not state()[13]
 p(4);p(5);assert get(c).infoPage==2 and not state()[13]
 tick();assert len(trace)==n
 p(0);p(0)
 # First real device sample reproduced with two discarded conversions per channel.
 raw.update({16:1609,18:1494});put(V30,1603);put(0xe0042000,0x8f584511)
 w(MEM+200,25);w(0x20002cec,1)
 w(NOW,90000,4);setx(w,'theme',1);w(MEM+74,0)
 before=bytes(c.mem_read(loc,192));trace.clear()
 checked(lambda:call('battery_ui'))
 assert get(c).therm==69 and trace==[16]*8+[18]*8
 assert before==bytes(c.mem_read(loc,192))
 checked(lambda:call('battery_ui'));assert len(trace)==16
 p(4);p(4);p(5);start()
 assert state()[10]==284 and get(c).therm==69
 snap(a,'sensor_en')
 p(0);p(0)
 fail[0]=18;w(NOW,95000,4)
 checked(lambda:call('battery_ui'));assert not get(c).therm
 fail[0]=0;w(NOW,100000,4);checked(lambda:call('battery_ui'));assert get(c).therm==69
 print('PASS: consent, trimmed samples, CAL/NOM, min/max, rollover, stop, exit, 7 ADC guards, 2 timeouts, 5 invalid readings, register restoration, session limit.',flush=True)
scene=Sim([extra,verify,end]);scene.hw['physical']=True;scene.hw['adc17']=True
render(data,1,scene,battery=(3950,0,0))
(OUT/'temp017.json').write_text(json.dumps(dict(sha256=digest(data),source='synthetic ADC1',screens=report),indent=2),'utf8')
