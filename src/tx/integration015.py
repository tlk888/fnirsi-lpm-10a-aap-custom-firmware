from xt012 import *
def integration(a,c,w,g,call,d,p,dr):
 w(0x20002c48+0xa4,0)
 saving(a,c,w,g,call,d,p,dr)
 w(0x20002c48+0xa4,0)
 addr=0x807f800;ram=0x20002c48
 # TX 014 and factory data with the old Chinese selector share the same fallback.
 assert g(addr+165)==1
 w(addr+165,2);call(0x6f7c);assert g(ram+165)==1 and not g(MEM+74)
 w(ram+162,2);w(ram+163,5);w(ram+164,0);home(11)(a,c,w,g,call,d,p,dr);p(4);p(2);p(4)
 assert g(MODE)==11 and g(MODE+2)==1
 p(1)
 assert g(MODE)==11
 assert g(MEM+74)==1 and g(ram+165)==1
 snap(a,'native_ru')
 p(5);assert not g(MEM+74) and g(ram+165)==1
 snap(a,'native_en')
 p(1);p(0);p(2);p(4)
 assert g(MEM+72)==6 and g(MEM+74)
 p(1);assert g(MEM+74) and get(c).theme==1
 p(5);assert g(MEM+74) and not get(c).theme
 p(0);p(0);assert g(MODE)==2 and not g(MEM+72)
 def crc(v):
  x=0x5d
  for j in range(20):x=((x<<1)^(7 if ((x>>7)^(v>>j))&1 else 0))&255
  return x
 for tag in [3,5,9,10,12,15]:
  v=1|2|(19<<2)|(7<<8)|(2<<13)|(1<<16)|(2<<17)|(1<<19)
  score=43 if tag<10 else 0
  w(addr+165,score or 1);w(addr+200,(tag<<28)|((crc(v)^score)<<20)|v,4)
  call('read_settings',ram,addr,200)
  assert get(c).best==score and not get(c).theme and g(ram+165)==1 and get(c).threshold==[3,5,9,10,12,15].index(tag)%3
  assert [g(MEM+i) for i in [74,75,76,77,181]]==[1,1,69,7,2] and get(c).qmute and get(c).mute and get(c).target==2
 print('legacy settings OK')
scene=Sim([extra,integration,end]);scene.hw['physical']=True
render(data,1,scene,battery=(3950,0,0))
