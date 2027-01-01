"""Export edited layers from an open copy of Heritage.blend. Use -- --check for a dry run."""
from pathlib import Path
import bpy,sys,numpy as np,struct
from mathutils import Matrix
target=Path(__file__).resolve().parents[1]/'Content/Heritage'
graph=bpy.context.evaluated_depsgraph_get()
for name,layers,origin in ([('Passage',(7,8,9,10),(0,0,0))] if any(ob.name.startswith('07 |') for ob in bpy.context.scene.objects) else [('Sophora',(1,2),(16791,-531,1600)),('Garden',(3,4,5,6),(0,0,0))]):
 data=[];indices=[];offset=0
 for layer in layers:
  objs=[ob for ob in bpy.context.scene.objects if ob.type=='MESH' and ob.name.startswith('%02d |'%layer)]
  assert objs,layer
  for obj in objs:
   ev=obj.evaluated_get(graph)
   m=ev.to_mesh(preserve_all_data_layers=True,depsgraph=graph)
   transform=Matrix.Translation(tuple(-x for x in origin))@ev.matrix_world
   m.transform(transform)
   if transform.determinant()<0:m.flip_normals()
   m.update()
   pigment=m.color_attributes['Pigment']
   assert pigment.domain=='POINT'
   n=len(m.vertices)
   p=np.empty((n,3),'f');norm=np.empty_like(p);color=np.empty((n,4),'f')
   m.vertices.foreach_get('co',p.ravel())
   m.vertices.foreach_get('normal',norm.ravel())
   pigment.data.foreach_get('color',color.ravel())
   m.calc_loop_triangles()
   tri=np.empty((len(m.loop_triangles),3),np.int32)
   m.loop_triangles.foreach_get('vertices',tri.ravel())
   data.append(np.column_stack((p,norm,color[:,:3])).astype('<f4'))
   indices.append(tri[:,::-1]+offset);offset+=n
   ev.to_mesh_clear()
 p=np.concatenate(data);tri=np.concatenate(indices)
 assert np.isfinite(p).all() and tri.max()<len(p)
 print(name,len(p),len(tri))
 path=target/(name+'.meshbin')
 if '--check' in sys.argv:
  with path.open('rb') as f:
   assert struct.unpack('<ii',f.read(8))==(len(p),tri.size)
   old=np.fromfile(f,dtype='<f4',count=p.size).reshape(p.shape)
   assert np.max(abs(old[:,:3]-p[:,:3]))<.01
   assert np.array_equal(np.fromfile(f,dtype='<i4'),tri.ravel())
 else:
  with path.with_suffix('.tmp').open('wb') as f:
   f.write(struct.pack('<ii',len(p),tri.size));p.tofile(f);tri.tofile(f)
  path.with_suffix('.tmp').replace(path)