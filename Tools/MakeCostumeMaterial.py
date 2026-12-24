"""Run with UE's PythonScriptPlugin in the editor, never required by the packaged game."""
import unreal as ue
lib = ue.MaterialEditingLibrary
assets = ue.EditorAssetLibrary
folder = "/Game/LingQi/Materials"
name = "M_Warden"
path = folder + "/" + name
if assets.does_asset_exist(path):
    raise RuntimeError('M_Warden already exists. Keep the saved graph or generate under a new name.')
else:
    material = ue.AssetToolsHelpers.get_asset_tools().create_asset(name, folder, ue.Material, ue.MaterialFactoryNew())
assert material
material.set_editor_property("two_sided", True)

def node(cls, x, y, **data):
    expr = lib.create_material_expression(material, cls, x, y)
    for key, value in data.items():
        expr.set_editor_property(key, value)
    return expr

def wire(src, dest, key, channel=""):
    assert lib.connect_material_expressions(src, channel, dest, key), key

def shader(label, code, args, x, y):
    inputs = []
    for key, src in args:
        i = ue.CustomInput()
        i.set_editor_property("input_name", key)
        inputs.append(i)
    expr = node(ue.MaterialExpressionCustom, x, y, description=label, code=code,
                output_type=ue.CustomMaterialOutputType.CMOT_FLOAT3, inputs=inputs)
    for key, src in args:
        wire(src, expr, key)
    return expr

tint = node(ue.MaterialExpressionVertexColor, -1250,-270)
uv = node(ue.MaterialExpressionTextureCoordinate, -1250,50,coordinate_index=0)
spec = node(ue.MaterialExpressionTextureCoordinate,-1250,310,coordinate_index=1)
surface = shader("Dye grain and threads", """
float2 p=Coords;
float2 w=fwidth(p);
float2 q=floor(p*4.1);
float3 h=frac(float3(q.xyx)*float3(0.1031,0.11369,0.13787));
h+=dot(h,h.yzx+19.19);
float grain=frac((h.x+h.y)*h.z)-0.5;
float cloth=smoothstep(0.68,0.88,Properties.x);
float threads=sin(28*p.x)*sin(27*p.y);
float micro=1-smoothstep(.16,.65,max(w.x,w.y));
float pattern=sin(p.x*3.8+sin(p.y*1.9))*sin(p.y*3.8);
float variation=1.0+micro*(grain*.17+threads*cloth*.135)+.045*pattern*cloth;
return max(0,Tint.rgb*variation);
""",[("Tint",tint),("Coords",uv),("Properties",spec)],-700,-330)
response = shader("Tanned leather / woven cloth / forged metal", """
float2 p=Coords;
float age=sin(p.x*2.6+sin(7*p.y))*sin(3.1*p.y);
float scuff=sin(p.y*35+sin(p.x*.9));
float micro=1-smoothstep(.13,.5,max(fwidth(p.x),fwidth(p.y)));
return float3(saturate(Properties.x+.045*age+.038*scuff*micro),saturate(Properties.y),.30);
""",[("Coords",uv),("Properties",spec)],-720,160)
normal=shader("Weave and hammered surface", """
float2 p=Coords;
float fade=1-smoothstep(.13,.48,max(fwidth(p.x),fwidth(p.y)));
float2 weave=sin(p*float2(31,27))*cos(p.yx*22);
float2 worn=sin(p*3.2+sin(p.yx*5.2));
return normalize(float3(weave*fade*.125*smoothstep(.37,.89,Properties.x)+worn*.026,1));
""",[("Coords",uv),("Properties",spec)],-630,540)
assert lib.connect_material_property(surface,"",ue.MaterialProperty.MP_BASE_COLOR)
assert lib.connect_material_property(normal,"",ue.MaterialProperty.MP_NORMAL)
for n, prop in enumerate([ue.MaterialProperty.MP_ROUGHNESS,ue.MaterialProperty.MP_METALLIC,ue.MaterialProperty.MP_SPECULAR]):
    mask = node(ue.MaterialExpressionComponentMask,-300,40+n*120,r=n==0,g=n==1,b=n==2,a=False)
    wire(response,mask,"")
    assert lib.connect_material_property(mask,"",prop)
lib.recompile_material(material)
assert assets.save_loaded_asset(material,only_if_is_dirty=False)
ue.log("LQ_MATERIAL_WRITTEN "+path)
