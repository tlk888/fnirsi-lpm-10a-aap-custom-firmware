"""Additional alternate theme traversal, compare incremental and clean renders at the LCD."""
import aap012 as a
import json,sys
sy,sites=json.loads((a.OUT/'candidate.json').read_text())
a.build=lambda:((a.OUT/'candidate.dat').read_bytes(),sy,{int(k):v for k,v in sites.items()})
from xt012 import *
def walk16(a,c,w,g,call,d,p,dr):
 t,r=map(int,sys.argv[1:3])
 name=f'lcd_{t}_{r}_'
 c.mem_map(0x40010000,4096)
 w(0x20002c48+0xa4,1);w(MEM+74,r)
 setx(w,'theme',t);w(MEM+200,25);setx(w,'therm',69)
 d(2)
 for i in range(12):
  if i:
   if t==1:p(2)
   else:home(i)(a,c,w,g,call,d,p,dr)
  assert g(MEM+73)==i
  setx(w,'thermAt',g(NOW,4)>>8,2);setx(w,'therm',69);call('voltage')
  k=name+str(i).zfill(2)
  ref=snap(a,k+'m')
  d(2)
  diff=ImageChops.difference(ref,a.lcd.image()).getbbox()
  assert not diff,(i,diff)
  p(4)
  assert g(MODE)==[5,4,8,6,7,7,10,10,9,2,2,2][i]
  if i==3:
   w(0x20000299,2);a.hw['gpio']=1;call('net_tick');dr();call('flash_ui')
   w(0x20000299,0)
  pic=snap(a,k)
  assert len(set(pic.crop((12,30,93,46)).get_flattened_data()))>1,('missing title',i)
  assert len(set(pic.crop((150,4,190,20)).get_flattened_data()))>1,('battery',i)
  if t==1 and i in (0,1,2,3,5,7,9,10,11):
   y={0:286,2:290,3:266,11:288}.get(i,287)
   left,right=(19,213) if i==3 else (14,224) if i==0 else (12,223)
   for line in range(y-3,y+19):
    stripe=a.lcd.pixels[240*line+left:240*line+right]
    assert 0 not in stripe and stripe.count(0x0906)>80,(i,line)
  if i in (9,10):
   call('net_tick')
   a.reg.update({0:0x1000,1:0x24,4:0x1e1,5:0x1e1,9:512,10:0x3801,14:6,17:0xbc40,21:0})
   for j in range(8):
    w(NOW,g(NOW,4)+500,4);call('net_tick')
   dr()
   if i==10:assert get(c).store.errors.at[0]==0 and get(c).qtime-get(c).qstart==4000
   for page in range(4):snap(a,k+'p'+str(page));p(1)
  p(0)
  assert (g(MODE),g(MEM+72),g(MEM+73))==(2,0,i)
  print('PASS',k,flush=True)
 if t==1:
  p(2);assert not g(MEM+73);p(3);assert g(MEM+73)==11
scene=Sim([extra,walk16,end]);scene.hw['physical']=True
render(data,1,scene,battery=(3950,0,0))
