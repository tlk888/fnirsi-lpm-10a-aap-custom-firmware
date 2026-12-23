"""Battery and CPU status drawing. Uses the real Thumb image and simulated GPIO values."""
import aap012 as a
import json
sy,sites=json.loads((a.OUT/'candidate.json').read_text())
a.build=lambda:((a.OUT/'candidate.dat').read_bytes(),sy,{int(k):v for k,v in sites.items()})
from xt012 import *
from font015 import ROWS
def check(a,c,w,g,call,d,p,dr):
 w(0x20002c48+0xa4,1)
 w(0x200001cc,0x20003220,4)
 for n,pct in [(0,0),(1,0),(5,1),(240,24),(996,100),(1000,100)]:
  w(NOW,1,4)
  for m in range(1000):
   if m in (0,n):w(0x20000198,0x20003420 if m<n else 0x20003220,4)
   call('led_tick')
  assert g(MEM+200)==pct+1
 print('Six 1000-tick CPU samples passed',flush=True)
 def text(x,y,s):
  for j,ch in enumerate(s):
   for i,mask in enumerate(bytes.fromhex(ROWS[ord(ch)-32][0])):
    row=a.lcd.pixels[240*(y+i)+x+8*j:240*(y+i)+x+8*j+8]
    assert [int(v==65535) for v in row]==[int(bool(mask&(128>>k))) for k in range(8)],(s,j,i)
 w(MEM+200,101)
 for theme in (1,2):
  setx(w,'theme',theme);d(2)
  p(4)
  port=[a.lcd.pixels[240*y+98:240*y+143] for y in range(22)]
  assert any(0x7e0 in r for r in port)
  for n in (0,9,10,37,100):
   setx(w,'therm',69);w(MEM+200,n+1);call('voltage');s=str(n)+'%'
   text(38-4*len(s),4,s);text(68,4,'28')
   assert port==[a.lcd.pixels[240*y+98:240*y+143] for y in range(22)]
   for j in range(10):
    bar=0x0353 if theme==1 else 0x0349
    for y in range(7,18):
     q=a.lcd.pixels[y*240+23+3*j]
     assert q in (65535,bar if j<(n+5)//10 else 0x1104)
  hdr=list(a.lcd.pixels[24*240:52*240])
  for pct,charge in [(10,0),(20,0),(30,0),(100,0),(40,1)]:
   w(MEM+143,pct);a.hw['input'][0x7bc8]=charge
   call('voltage')
   assert hdr==a.lcd.pixels[24*240:52*240]
   text(22,4,'100%');text(150,4,'3.95V')
   col=0x47f3 if charge else 0xfa49 if pct<=20 else 0x4dff if theme==1 else 0x47f3
   frame=0x322a if theme==1 else 0x2a0a
   for j in range(10):
    assert a.lcd.pixels[12*240+200+3*j]==(col if j<pct//10 else frame)
    assert a.lcd.pixels[12*240+202+3*j]==0
   if pct==20:snap(a,'low16_'+str(theme))
  a.hw['input'][0x7bc8]=0
  p(0)
 print('Two themes, 10 battery states. Glyphs and headers intact',flush=True)
scene=Sim([extra,check,end]);scene.hw['physical']=True
render(data,1,scene,battery=(3950,0,0))
