from xt012 import *
def theme_check(theme,ru):
 def op(a,c,w,g,call,d,p,dr):
  c.mem_map(0x40010000,4096)
  w(0x20002c48+0xa4,1);w(MEM+74,ru)
  setx(w,'theme',theme);setx(w,'therm',69)
  w(0x200001cc,0x20003220,4)
  for n in range(1000):
   if n in (0,240):w(0x20000198,0x20003420 if n==0 else 0x20003220,4)
   w(NOW,n,4);call('led_tick')
  assert g(MEM+200)==25
  d(2)
  def pic(k):return snap(a,f'theme{theme}_{ru}_{k}')
  p(2)
  if theme==1:p(2)
  assert g(MEM+73)==2
  pic('home')
  if theme:
   assert sum(a.lcd.pixels[12*240+200+3*i]!=[0,0x322a,0x2a0a][theme] for i in range(10))==g(MEM+143)//10
  p(4);assert g(MODE)==8
  pic('qc')
  assert g(0x200000e8+4*21,4)==BIAS+0x48cc5
  def pins():
   return [a.lcd.pixels[240*(275-j*27)+43] for j in range(8)]
  colors=[0xfc20,0xfc20,0x3667,0x249f,0x249f,0x3667,0xb32a,0xb32a]
  assert pins()==colors,pins()
  w(0x20000220,3)
  for j in range(8):
   w(0x20010840,0x7e0 if j%2 else 0xf800,4);call(0xdfc8,201,79+27*j,215,93+27*j)
  cells=lambda:[a.lcd.pixels[240*y+198:240*y+219] for y in range(76,286)]
  cells0=cells();p(1)
  pic('qcA')
  assert cells0==cells() and g(0x20000220)==3 and g(MEM+75)==1
  assert pins()==[colors[k] for k in (2,5,0,3,4,1,6,7)]
  p(5);assert pins()==colors
  p(0);assert g(MEM+73)==2 and not g(MEM+72)
  if theme==1:p(5)
  else:home(10)(a,c,w,g,call,d,p,dr)
  assert g(MEM+73)==10
  pic('page3')
  p(4);p(1);pic('link');p(0)
  p(2 if theme==1 else 1);p(4);pic('system');p(2);p(4);pic('stock');p(0);p(2);p(4)
  assert g(MEM+72)==6
  pic('theme')
  for i in range(3):
   p(1);assert get(c).theme==(theme+i+1)%3 and g(MEM+74)==ru
  p(0);p(0);assert g(MEM+73)==11
  pic('back')
  print("theme OK",theme,ru,flush=True)
 return op
t=int(sys.argv[1]);r=int(sys.argv[2])
scene=Sim([extra,theme_check(t,r),end]);scene.hw['physical']=True
render(data,1,scene,battery=(3950,0,0))
