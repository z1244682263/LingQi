# Run from Heritage.py after the tree. World coordinates in cm.
random.seed(777)
def block(p,w,h,t,color):
 x,y,z=p
 k=len(verts)
 for i,dx in enumerate([-t/2,-t/2+2,t/2]):
  for a,b in [(-1,-.8),(-.9,-1),(.9,-1),(1,-.8),(1,.8),(.9,1),(-.9,1),(-1,.8)]:
   verts.append((x+dx+r(-.6,.6),y+a*(w*.5-(1 if not i else 0)),z+b*(h*.5-(1 if not i else 0))))
   colors.append(color)
  if i:
   for j in range(8):
    l=k+(j+1)%8
    faces.append((k+j-8,l-8,l,k+j))
  k+=8
 faces.extend([tuple(reversed(range(k-24,k-16))),tuple(range(k-8,k))])
for x,mid,width in [(17060,752,1122),(16809,1074,431)]:
 for j in range(4):
  y=mid-width/2
  while y<mid+width/2-7:
   w=min(r(31,71),mid+width/2-y)
   if x<17000 or not 497<y+w/2<777:
    block((x+r(-3,2),y+w/2,1631+j*15),w-1,14,27,random.choice([0x605756,0x756e68,0x555355,0x756b62]))
   y+=w
# Raked pantiles with raised lips
for i in range(-31,32):
 y=752+i*20
 for j in range(15):
  u=j/15
  a=V((17485-514*u,y,2638-286*u+r(-1,1)))
  tube([a,a+V((-32,0,-18)),a+V((-37,0,-20))],[8.2,9.4,10.3],10,random.choice([0x364152,0x485061,0x394556,0x555661]))
 tube([(16965,y,2351),(16960,y,2351),(16957,y,2351)],[10,10,7],12,0x616473)
for i in range(-30,31):
 tube([(17485,742+i*21,2658),(17485,765+i*21,2658)],[22,24],16,0x485367)
for y,s in [(115,-1),(1389,1)]:
 curve([(17485,y,2656),(17485,y+26*s,2668),(17485,y+39*s,2696),(17485,y+18*s,2710)],[22,16,9,1],13)
def leaf(p,d,width,color):
 side=d.cross(V((.28,.14,1))).normalized()*width
 if not side.length:return
 k=len(verts)
 verts.extend([p,p+d*.44+side,p+d,p+d*.44-side,p+d*.53+Z*width*.36])
 colors.extend([color]*5)
 for j in range(4):
  faces.append((k+j,k+(j+1)%4,k+4))
  faces.append((k+4,k+(j+1)%4,k+j))
def ivy(x,y,z,h):
 for i in range(14):
  length=h*r(.32,1.0)
  p=V((x,y+r(-58,58),z))
  for j in range(int(length/15)):
   q=p+V((r(-3,3),r(-9,9),-15))
   tube([p,q],[1.5,1.3],5,0x574331)
   for s in (-1,1):
    leaf(q,V((-r(4,18),s*r(4,16),r(-21,8))),r(5,11),random.choice([0x506039,0x74814d,0x935433,0x465639,0x475537]))
   p=q
ivy(17037,249,2310,319)
ivy(17042,821,2311,210)
ivy(16788,1236,2014,255)
for y in [275,504,707,902,1290]:
 for j in range(7):
  p=V((17078,y+r(-45,45),r(1900,2293)))
  for i in range(random.randint(3,11)):
   q=p+V((0,r(-9,9),-r(4,14)))
   tube([p,q],[1,.59],4,0x614c46)
   p=q
layer('03 | Chipped courses, fired tiles and ivy')
for i in range(3100):
 a=r(0,tau);l=r(330,1250)
 p=V((16791,-531,1602))+R(a)*l
 if p.y<-1810 or p.y>82 or (p.x<16550 and abs(p.y+505)<113):continue
 leaf(p,R(r(0,tau))*r(7,21)+Z*r(-1,4),r(2,5),random.choice([0xb67034,0x6d3928,0x967043,0x704030]))
for i in range(208):
 a=r(0,tau);l=r(360,796)
 p=V((16791,-531,1599))+R(a)*l
 if p.y>60 or (p.x<16550 and abs(p.y+505)<123):continue
 for j in range(12):
  leaf(p,R(r(0,tau))*r(7,34)+Z*r(11,53),r(1,4),random.choice([0x6f603b,0x626539,0x475333]))
layer('04 | Drifts at the roots')
for side in (-1,1):
 for x,y in [(775,424),(775,733)]:
  for j in range(5):
   block((x+6,y*side,11+j*19),165-j*8,18,23,0x44535c)
 for h in [593,719]:
  for j in range(4):
   y=side*(215-j*14)
   z=h+(1 if h<656 else -1)*(4+j*5)
   tube([(732,y,z),(732,y-25*side,z),(732,y-25*side,z+(7 if h<656 else -7))],[2.2,2.2,1.6],7,0xb9a674)
 for j in range(8):
  y=side*(290+j*21)
  curve([(713,y,766),(687,y,783),(677,y,793),(693,y,796)],[9,8,6,2],9,3,0x6c6860)
layer('05 | Gate bronze scrolls and stone plinths')
# Fibres wound around each pendant neck
for x,y,z in [(16448,-512,1725),(16456,-488,1715)]:
 for j in range(4):
  p=V((x-4,y,z+29+j*1.04))
  tube([p+R(tau*i/22)*2.1 for i in range(23)],[.59]*23,7,0x901616)
 for j in range(3):
  p=V((x-1.69,y+(-1 if j%2 else 1)*r(6,10),z-34))
  tube([p,p+Z*3,p+Z*7+V((0,.7,0))],[.21,.13,.016],4,0x62351d)
layer('06 | Bound knots and end checks')
save('Garden')
# Place the tree at its actual location in Blender, preserving local runtime coordinates
for ob in scene.objects:
 if ob.name.startswith(('01','02')):ob.location=(16791,-531,1600)
 mat=bpy.data.materials.new(ob.name)
 mat.use_nodes=True
 bs=mat.node_tree.nodes.get('Principled BSDF')
 attr=mat.node_tree.nodes.new('ShaderNodeVertexColor');attr.layer_name='Pigment'
 mat.node_tree.links.new(attr.outputs['Color'],bs.inputs['Base Color'])
 bs.inputs['Roughness'].default_value=.86
 ob.data.materials.append(mat)
for area in bpy.context.screen.areas:
 if area.type=='VIEW_3D':
  area.spaces.active.clip_end=60000
  area.spaces.active.region_3d.view_location=(16791,0,2530)
  area.spaces.active.region_3d.view_distance=4300
  area.spaces.active.shading.color_type='VERTEX'