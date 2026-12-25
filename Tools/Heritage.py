"""Blender 5.3, centimetres. Author the tree and architectural relief in editable layers."""
import bpy,random,struct,numpy as np
from pathlib import Path
from math import *
from mathutils import Vector as V
root=Path(__file__).resolve().parents[1]
src=root/'Blender'
src.mkdir(exist_ok=True)
dst=root/'Content/Heritage'
dst.mkdir(exist_ok=True)
bpy.ops.wm.read_factory_settings(use_empty=True)
scene=bpy.context.scene
scene.unit_settings.system='METRIC'
scene.unit_settings.scale_length=.01
random.seed(511)
r=random.uniform
Z=V((0,0,1))
def R(a):return V((cos(a),sin(a),0))
verts=[];faces=[];colors=[];parts=[]
def tube(path,radii,n=9,dye=0x685448,groove=0):
 start=len(verts)
 path=list(map(V,path))
 for i,p in enumerate(path):
  t=(path[min(len(path)-1,i+1)]-path[max(0,i-1)]).normalized()
  if not i:u=t.orthogonal().normalized()
  v=t.cross(u).normalized();u=v.cross(t).normalized()
  k=len(verts)
  for j in range(n):
   a=tau*j/n
   s=a+i*.025
   w=1+groove*(.52*sin(9*s)+.29*sin(17*s+.5)+.19*cos(27*s))
   verts.append(p+(u*cos(a)+v*sin(a))*radii[i]*w)
   colors.append(dye)
   if i:
    l=k+(j+1)%n
    faces.append((k+j-n,l-n,l,k+j))
 faces.extend([tuple(reversed(range(start,start+n))),tuple(range(k,k+n))])
def layer(name,merge=False):
 mesh=bpy.data.meshes.new(name)
 mesh.from_pydata(verts,[],faces);mesh.update()
 ob=bpy.data.objects.new(name,mesh)
 scene.collection.objects.link(ob)
 bpy.context.view_layer.objects.active=ob
 if merge:
  mesh.remesh_voxel_size=8
  bpy.ops.object.voxel_remesh()
  sm=ob.modifiers.new('Heal unions','SMOOTH');sm.iterations=5;sm.factor=.54
  bpy.ops.object.modifier_apply(modifier=sm.name)
  tex=bpy.data.textures.new('Cambium','CLOUDS');tex.noise_scale=41;tex.noise_depth=2
  mod=ob.modifiers.new('Burls','DISPLACE');mod.texture=tex;mod.strength=28
  bpy.ops.object.modifier_apply(modifier=mod.name)
  mesh=ob.data
 n=len(mesh.vertices)
 p=np.empty((n,3),'f');mesh.vertices.foreach_get('co',p.ravel())
 if merge:
  x,y,z=p.T
  a=np.arctan2(y,x)+.00078*z+.028*np.sin(z*.025+x*.01)
  skin=np.sin(a*31)+.55*np.sin(a*57+z*.015)+.44*np.sin(83*a)
  gain=np.clip((860-z)/380,0,1)
  h=skin*4.1*gain
  p[:,0]+=h*np.cos(a);p[:,1]+=h*np.sin(a)
  mesh.vertices.foreach_set('co',p.ravel());mesh.update()
  tone=np.clip(.87+.23*skin*gain+.11*np.sin(x*.07+z*.043)+.14*np.cos(y*.15+z*.015),.3,1.5)
  c=tone[:,None]*np.array([.158,.099,.077])
  moss=np.clip((85-z)/109+.25*np.cos(x*.04+y*.03),0,.82)
  c=c*(1-moss[:,None])+moss[:,None]*np.array([.052,.081,.028])
 else:
  rgb=np.array(colors,dtype=np.int32)
  c=(((rgb[:,None]>>np.array([16,8,0]))&255)/255)**2.2
 col=mesh.color_attributes.new(name='Pigment',type='FLOAT_COLOR',domain='POINT')
 col.data.foreach_set('color',np.column_stack([c,np.ones(n)]).astype('f').ravel())
 mesh.polygons.foreach_set('use_smooth',np.ones(len(mesh.polygons),dtype=bool))
 mesh.update()
 norm=np.empty_like(p);mesh.vertices.foreach_get('normal',norm.ravel())
 mesh.calc_loop_triangles()
 tri=np.empty((len(mesh.loop_triangles),3),np.int32)
 mesh.loop_triangles.foreach_get('vertices',tri.ravel())
 parts.append((np.column_stack([p,norm,c]).astype('<f4'),tri[:,::-1].copy()))
 print(name,n,len(tri),flush=True)
 verts.clear();faces.clear();colors.clear()
def save(name):
 with (dst/(name+'.meshbin')).open('wb') as f:
  f.write(struct.pack('<ii',sum(len(a) for a,b in parts),sum(b.size for a,b in parts)))
  for a,b in parts:a.tofile(f)
  off=0
  for a,b in parts:(b+off).tofile(f);off+=len(a)
 parts.clear()
def curve(points,radii,n=14,steps=4,dye=0x645047,g=.09):
 p=list(map(V,points));out=[];rad=[]
 for i in range(len(p)-1):
  a,b,c,d=p[max(i-1,0)],p[i],p[i+1],p[min(i+2,len(p)-1)]
  for j in range(steps):
   t=j/steps
   out.append((2*b+(c-a)*t+(2*a-5*b+4*c-d)*t*t+(3*b-a-3*c+d)*t**3)*.5)
   rad.append(radii[i]*(1-t)+radii[i+1]*t)
 tube(out+[p[-1]],rad+[radii[-1]],n,dye,g)
curve([(0,0,-76),(5,8,44),(19,27,177),(6,9,335),(-44,-58,495),(21,-96,667),(61,-48,846),(16,-90,1000)], [353,319,295,235,213,201,142,77],108,5,g=.108)
for i in range(19):
 a=pi+.64+i*(tau-1.28)/18
 d=R(a);e=R(a+pi/2);l=r(520,975);w=r(53,113)
 curve([d*120+Z*r(369,570),d*227+Z*216,d*338+Z*98,d*l*.76+e*r(-91,91)+Z*32,d*l+e*r(-102,102)-Z*30],[w*.77,w,w*.79,w*.38,9],23)
for i in range(22):
 a=tau*i/22
 curve([R(a+j*.086)*(292-j*14+12*sin(i+j))+V((5,14,109+j*63)) for j in range(8)],[28,24,31,28,24,27,17,8],9,2)
arms=[
[(0,-62,500),(-35,-285,762),(-78,-542,843),(-11,-811,817),(38,-1078,995)],
[(0,-52,620),(60,-247,972),(155,-203,1280),(99,-398,1510),(142,-458,1800)],
[(25,-71,585),(142,159,858),(165,263,1130),(189,541,1295),(268,854,1315)],
[(51,-62,778),(-124,47,1135),(-95,211,1462),(-180,145,1730),(-136,259,1950)],
[(-45,-55,522),(-266,-130,719),(-411,-350,906),(-641,-357,1040),(-734,-562,1241)],
[(44,-69,644),(319,-139,896),(512,-327,952),(734,-366,1210),(800,-617,1321)],
[(0,0,731),(-301,202,912),(-518,360,974),(-684,680,1157),(-637,826,1323)],
[(0,-86,735),(13,-430,1137),(-83,-689,1271),(-103,-773,1548),(-215,-964,1687)]]
for a in arms:curve(a,[136,107,78,52,25],32,6,g=.15)
layer('01 | Fused heartwood and spreading roots',True)
def grow(p,d,w,depth):
 lateral=R(r(0,tau))
 path=[p]
 for i in range(5):
  d=(d.normalized()+R(r(0,tau))*r(.08,.55)+Z*r(-.2,.25)).normalized()*d.length
  q=path[-1]+d*.2
  if q.y>410 and q.x>-570:q.z=max(q.z,1190+.15*q.y)
  path.append(q)
 tube(path,[w,w*.87,w*.74,w*.55,w*.32,w*.12],8 if depth>1 else 5,random.choice([0x524047,0x65514b,0x554446,0x40323a]),.08)
 if depth:
  for j in (2,4,5):
   v=(d.normalized()*.66+R(r(0,tau))*.69+Z*r(-.22,.67)).normalized()
   grow(path[j],v*d.length*r(.48,.77),w*(.48 if j!=5 else .33),depth-1)
for arm in arms:
 for i in (2,3,4):
  for s in (-1,1):
   d=(V(arm[i])-V(arm[i-1])).normalized()+R(r(0,tau))*.85+Z*r(-.15,.75)
   grow(V(arm[i]),d.normalized()*r(261,538),68-10*i,4)
layer('02 | Winter tracery')
save('Sophora')
exec((root/'Tools/Courtyard.py').read_text(encoding='utf8'))
bpy.context.preferences.filepaths.save_version=0
bpy.ops.wm.save_as_mainfile(filepath=str(src/'Heritage.blend'),compress=True)