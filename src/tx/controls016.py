from xt012 import *
def verify(a,c,w,g,call,d,p,dr):
 w(0x20002c48+0xa4,0)
 saving(a,c,w,g,call,d,p,dr)
 w(0x20002c48+0xa4,0)
 addr=0x807f800;ram=0x20002c48
 print("RAM",ct.sizeof(State),flush=True)
 p(4,6);assert g(MEM+72)==8
 setx(w,'shape',3,2)
 p(4);assert get(c).shape==9
 p(3);assert get(c).paused
 def tick(t):
  w(NOW,t*16,4);call('led_tick');dr()
 for j in range(20):tick(j)
 assert get(c).line==0
 p(3);call('tick_mode');dr();assert not get(c).paused and get(c).line==0
 for n in range(59): tick(n)
 assert get(c).line==0
 tick(59);assert get(c).line==1
 p(2);assert any(get(c).store.grid)
 def clear(n):
  for i in range(14):w(x+State.store.offset+4*i,0 if i<14-n else 0x11111011,4)
  setx(w,'shape',[0,1,9,73][n],2);setx(w,'col',2);setx(w,'line',14-n)
  call('settle');assert not any(get(c).store.grid)
 for lines,score in [(1,1),(2,4),(3,10)]:
  clear(lines);assert get(c).score==score and get(c).best==score
 assert get(c).lines==6
 for level in range(36):
  setx(w,'lines',7*level);setx(w,'step',0);setx(w,'line',0)
  for n in range(59-level):tick(n)
  assert get(c).line==0
  tick(59-level);assert get(c).line==1
 for t in (0,1,2):
  for ru in (0,1):
   setx(w,'theme',t);w(MEM+74,ru)
   setx(w,'paused',2);p(4)
   for j in range(2):
    if j:w(x+State.store.offset+4*6,0x01101210,4)
    call('board');region=lambda:a.lcd.pixels[240*60:240*275]
    before=region();p(3);assert region()!=before;p(3);assert region()==before,(t,ru,j)
    if t:
     col=0x6e5f if t==1 else 0x36ff
     assert all(a.lcd.pixels[y*240+11]==a.lcd.pixels[y*240+143]==col for y in range(60,275))
 setx(w,'theme',0);w(MEM+74,0)
 snap(a,'controls016')
 setx(w,'lines',249);setx(w,'score',498,2);clear(3)
 assert get(c).score==504 and get(c).paused==3
 p(4);assert get(c).score==0 and get(c).best==504 and not get(c).paused
 p(0);assert g(MEM+72)==0
 for theme in (0,1,2):
  for threshold in (0,1,2):
   for best in (0,1,55,85,170,255,256,257,504):
    def reset():
     setx(w,'best',0,2);setx(w,'theme',0);setx(w,'threshold',0);w(MEM+76,0)
    setx(w,'best',best,2);setx(w,'theme',theme);setx(w,'threshold',threshold);w(MEM+76,69)
    call(0x71ac);reset();call(0x6f7c)
    assert (get(c).best,get(c).threshold,get(c).theme,g(ram+165),g(MEM+76))==(best,threshold,theme,1,69)
    word=g(addr+200,4)
    for bit in range(32):
     reset();w(addr+200,word^(1<<bit),4);call('read_settings',ram,addr,200)
     assert not g(MEM+76),(theme,threshold,best,bit)
    w(addr+200,word,4)
    if theme or best:
     for bit in range(8):
      reset();w(addr+165,(best&255)^1^(1<<bit));call('read_settings',ram,addr,200)
      assert not g(MEM+76)
 print("PASS controls, 36 speeds, 1-3 simultaneous rows, 81 save/load scenarios and single-bit errors",flush=True)
scene=Sim([extra,verify,end]);scene.hw['physical']=True
render(data,1,scene,battery=(3950,0,0))
