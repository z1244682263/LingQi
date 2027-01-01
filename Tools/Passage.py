"""Blender extension for the street. All dimensions in cm."""
from pathlib import Path
exec(Path(__file__).with_name('Heritage.py').read_text(encoding='utf8').split('curve([(0,0,-76)')[0])
from mathutils.geometry import convex_hull_2d
random.seed(928)
def strip(rows,shade):
 for j,row in enumerate(rows):
  k=len(verts)
  for i,p in enumerate(row):
   verts.append(p);colors.append(shade)
   if i*j:
    b=k+i;n=len(row)
    faces.extend([(b-n-1,b-n,b,b-1),(b-1,b,b-n,b-n-1)])
def rod(a,b,w,c):tube([a,b],[w,w],7,c)
# Fit tensioned cords to the convex envelope at successive heights.
with (dst/'Sophora.meshbin').open('rb') as f:
 n,_=struct.unpack('<ii',f.read(8))
 trunk=np.fromfile(f,dtype='<f4',count=n*9).reshape(-1,9)[:,:3]
origin=V((16791,-531,1600))
for j in range(7):
 z=344+j*14
 band=trunk[np.abs(trunk[:,2]-z-trunk[:,1]*(.125-j*.032))<9]
 vs=[V((x,y)) for x,y,_ in band]
 hull=[vs[i] for i in convex_hull_2d(vs)]
 line=[]
 for a,b in zip(hull,hull[1:]+hull[:1]):
  for k in range(max(1,ceil((b-a).length/4))):
   xy=a.lerp(b,k/max(1,ceil((b-a).length/4)))
   x,y=xy+xy.normalized()*8
   line.append(origin+V((x,y,z+y*(.125-j*.032))))
 line.append(line[0])
 tube(line,[5.4]*len(line),10,[0xb62621,0x982121,0xc23c23][j%3])
 if j==4:
  knot=min(line,key=lambda p:p.x+.4*abs(p.y+658))
  for i in (-1,1):
   curve([knot,knot+V((-17,i*25,-8)),knot+V((-22,i*39,19)),knot+V((-12,i*14,15)),knot],[4]*5,8,6,0xc33223)
   curve([knot,knot+V((-18,i*22,-53)),knot+V((-11,i*32,-91)),knot+V((-22,i*42,-134))],[5,4,4,2],8,6,0xb62721)
   tip=knot+V((-22,i*42,-134))
   rod(tip+Z*6,tip-Z*3,6,0xc69550)
   for j in range(13):
    d=R(j*2.4)
    curve([tip+d*2,tip+d*5-Z*14,tip+d*7-Z*(30+4*sin(j))],[1.5,1.2,.6],5,3,0xa72019)
layer('07 | Tensioned braid and knot')
metal=0x55504b
for side in (-1,1):
 def P(x,y,z):return V((x,side*y,z))
 for j in range(2,13):
  x=-315+j*795
  if (j+side)%4:
   w=random.choice([259,319,510])
   x+=random.choice([-85,60])
   tint=random.choice([0x794338,0x3e6c65,0x695843,0x354451])
   for i in range(11):
    u=x-w/2+i*w/11
    def top(a,t):return P(u+a*w/11,855-181*t,291-56*t-8*sin(t*pi)-2*sin(pi*a))
    col=tint if i%2 else random.choice([tint,0xa99e7b])
    strip([[top(a,t/6) for a in (0,.5,1)] for t in range(7)],col)
    strip([[top(a,1)-Z*k*(14+6*sin(pi*a)) for a in (0,.25,.5,.75,1)] for k in (0,1)],col)
   for k in (-1,1):
    u=x+k*w/2
    rod(P(u,850,162),P(u,674,234),2.4,metal)
   rod(P(x-w/2,674,234),P(x+w/2,674,234),2.8,metal)
  # bent rainwater pipes and clips
  u=-315+j*795+365
  curve([P(u,902,1090),P(u,902,390),P(u,844,307),P(u,844,63),P(u,798,27)],[7]*5,10,4,0x687778)
  for z in (59,171,264):rod(P(u,844,z),P(u,844,z+5),9,metal)
  for k in range(5):
   a=r(-354,354)+x
   p=P(a,697,12)
   for _ in range(15):
    d=R(r(0,tau))*r(3,23);h=r(13,55)
    strip([[p+d*t*t+Z*t*h+V((s*(1-t*.9),0,0)) for s in (-1.7,1.7)] for t in (0,.52,1)],random.choice([0x516136,0x827645,0x44543b]))
 for i in range(170):
  x=r(1130,9220);y=r(501,672)
  p=P(x,y,1);a=r(0,tau)
  strip([[p+R(a)*t*13+R(a+1.57)*s*4+Z*(2*sin(pi*t)+s) for s in (-1,1)] for t in (0,.5,1)],random.choice([0x936835,0x694c28,0xb69354]))
layer('08 | Market canvas, drainage and verge')
for side,x in [(-1,3020),(1,4560),(-1,6770),(1,8120)]:
 def B(u,z,v=0):return V((x+u,side*(725+v+.13*z),z+12))
 for cx in (-55,55):
  for w,c,d in [(34,0x15181d,2.9),(31,0x948574,1)]:
   tube([B(cx+w*cos(tau*i/44),36+w*sin(tau*i/44)) for i in range(45)],[d]*45,8,c)
  for i in range(18):rod(B(cx,36),B(cx+31*cos(i*tau/18),36+31*sin(i*tau/18)),.35,metal)
 for a,b in [((-55,36),(-17,76)),((-55,36),(0,33)),((0,33),(-19,86)),((0,33),(37,72)),((-17,76),(37,72)),((55,36),(31,93)),((30,92),(19,99))]:
  rod(B(*a),B(*b),1.9,0x7b4830)
 rod(B(-31,86),B(-9,86),4,0x2f2221)
 rod(B(19,99,-24),B(19,99,24),1.5,metal)
layer('09 | Parked cycles')
# Sloping roofs, screened belfry and lantern spire
for cx,cy,floor,count,w in [(20200,-2840,1750,5,536),(20850,3190,1570,3,615),(19200,-1100,1050,2,438)]:
 def C(x,y,z):return V((cx+x,cy+y,z))
 rod(C(0,0,-3300),C(0,0,floor),w*.72,0x202537)
 for i in range(count):
  h=floor+i*355
  span=w-i*45
  for a in (0,pi/2,pi,1.5*pi):
   def roof(u,t):
    return C(0,0,h+312+110*t**2+87*u**4*(1-t))+ (R(a)+R(a+pi/2)*u)*span*(1-t*.81)
   strip([[roof(j/16,t/7) for j in range(-16,17)] for t in range(8)],0x23283c)
   def wall(u,z,depth):return C(0,0,h+z)+(R(a)+R(a+pi/2)*u)*span*depth
   for level in (105,145):
    rod(wall(-1,level,.74),wall(1,level,.74),7,0x80564a)
   for j in range(-9,10):
    rod(wall(j/9,88,.74),wall(j/9,155,.74),5,0x714333)
   for j in range(-6,7):
    rod(wall(j/6,252,.56),wall(j/6,314,.87),9,0x67402f)
   for j in range(-6,7):
    p=C(0,0,h)+(R(a)+R(a+pi/2)*(j/6))*span*.59
    rod(p,p+Z*325,13,0x492d2b)
   tube([roof(j/16,0) for j in range(-16,17)],[19]*33,9,0x45516a)
  rod(C(0,0,h),C(0,0,h+346),span*.53,0x49323e)
 tube([C(0,0,h+390),C(0,0,h+538),C(0,0,h+772)],[96,29,2],14,0x68543d)
 for z in range(480,710,44):
  rod(C(0,0,h+z),C(0,0,h+z+11),67-(z-480)*.18,0x836243)
layer('10 | Distant ridge temples')
save('Passage')
for a in bpy.context.screen.areas:
 if a.type=='VIEW_3D':
  a.spaces.active.clip_end=70000
  a.spaces.active.region_3d.view_location=(10900,0,1600)
  a.spaces.active.region_3d.view_distance=14100
  a.spaces.active.shading.color_type='VERTEX'
bpy.context.preferences.filepaths.save_version=0
bpy.ops.wm.save_as_mainfile(filepath=str(src/'Passage.blend'),compress=True)