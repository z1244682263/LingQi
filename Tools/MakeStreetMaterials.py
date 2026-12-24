"""Create the procedural stone, lantern and night-sky shaders using UE editor APIs."""
import unreal as ue

lib=ue.MaterialEditingLibrary
assets=ue.EditorAssetLibrary
folder="/Game/LingQi/Materials"
def begin(name, sky=False):
    global mat
    path=folder+"/"+name
    if assets.does_asset_exist(path):
        mat=assets.load_asset(path)
        mat.set_editor_property('used_with_instanced_static_meshes',True)
        save()
        return False
        # Existing graphs may be rooted by class defaults. Preserve them and update usage flags.
    else:
        mat=ue.AssetToolsHelpers.get_asset_tools().create_asset(name,folder,ue.Material,ue.MaterialFactoryNew())
    mat.set_editor_property('used_with_instanced_static_meshes',True)
    if sky:
        mat.set_editor_property("two_sided",True)
        mat.set_editor_property("shading_model",ue.MaterialShadingModel.MSM_UNLIT)
        mat.set_editor_property("is_sky",True)
    return True
def node(cls,x,y,**props):
    e=lib.create_material_expression(mat,cls,x,y)
    for k,v in props.items(): e.set_editor_property(k,v)
    return e
def custom(y,code,links,scalar=False):
    args=[]
    for k in links:
        i=ue.CustomInput()
        i.set_editor_property("input_name",k)
        args.append(i)
    t=ue.CustomMaterialOutputType
    n=node(ue.MaterialExpressionCustom,-450,y,inputs=args,code=code,
           output_type=t.CMOT_FLOAT1 if scalar else t.CMOT_FLOAT3)
    for k,src in links.items(): assert lib.connect_material_expressions(src,"",n,k),k
    return n
def prop(src,target):
    assert lib.connect_material_property(src,"",target)
def save():
    lib.recompile_material(mat)
    assert assets.save_loaded_asset(mat,only_if_is_dirty=False)
    ue.log("LQ_MATERIAL_WRITTEN "+mat.get_name())

noise="""
struct QuarterNoise {
  float hash(float2 p) {
    float3 q=frac(float3(p.xyx)*float3(.1031,.103,.0973));
    q+=dot(q,q.yzx+33.33);
    return frac((q.x+q.y)*q.z);
  }
  float val(float2 p) {
    float2 i=floor(p),f=frac(p); f=f*f*(3-2*f);
    return lerp(lerp(hash(i),hash(i+float2(1,0)),f.x),
                lerp(hash(i+float2(0,1)),hash(i+1),f.x),f.y);
  }
  float fbm(float2 p) {
    float n=0,amp=.51;
    for (int i=0;i<5;i++) {
      n+=amp*val(p); amp*=.51;
      p=float2(p.x*1.62+p.y*1.22,p.y*1.62-p.x*1.22)+.94;
    }
    return n;
  }
};
QuarterNoise fn;
"""
P=ue.MaterialProperty
if begin("M_NightSky",True):
    view=node(ue.MaterialExpressionCameraVectorWS,-810,-200)
    prop(custom(-200,noise+"""
    float3 d=normalize(-Look.xyz);
    float3 sky=lerp(float3(.34,.17,.42),float3(.025,.022,.108),smoothstep(-.04,.55,d.z));
    float2 p=d.xy/(max(.04,d.z)+.09);
    float clouds=fn.fbm(p*2.7);
    sky=sky*(.24+clouds*clouds*1.7)+float3(.06,.05,.135)*smoothstep(.52,.84,clouds);
    float dist=length(d-normalize(float3(1,-.173,.376)));
    sky+=float3(.5,.62,.91)*exp(-dist*8)*.67;
    sky+=float3(2.3,2.42,2.67)*(1-smoothstep(.062,.064,dist))*(.63+.42*fn.fbm(p*52));
    sky+=step(.996,fn.hash(floor(p*180)))*.45*smoothstep(.24,.57,d.z);
    return sky;
    """,{"Look":view}),P.MP_EMISSIVE_COLOR)
    save()

if begin("M_OldStreet"):
    position=node(ue.MaterialExpressionWorldPosition,-950,-420)
    color=node(ue.MaterialExpressionVectorParameter,-950,-170,parameter_name="Dye",default_value=ue.LinearColor(.1,.1,.1,1))
    glow=node(ue.MaterialExpressionScalarParameter,-950,130,parameter_name="Radiance",default_value=0.)
    pave=node(ue.MaterialExpressionScalarParameter,-950,350,parameter_name="Paving",default_value=0.)
    args={"Loc":position,"Dye":color,"Paving":pave}
    prop(custom(-300,noise+"""
    float2 p=float2(Loc.x+.73*Loc.z,Loc.y+.29*Loc.z);
    float grain=.5*fn.val(p*.38)+.5*fn.val(p*.079);
    float aged=fn.val(p*.014);
    float tone=.60+.45*grain+.38*aged;
    if(Paving>.5){
        float2 uv=p/float2(118,74);
        uv.x+=.5*fmod(floor(uv.y),2);
        float2 gap=abs(frac(uv)-.5);
        float grout=smoothstep(.483,.498,max(gap.x,gap.y));
        tone*=lerp(.66,1.22,fn.hash(floor(uv)))*(1-.62*grout);
    }
    return Dye*max(tone,.1);
    """,args),P.MP_BASE_COLOR)
    prop(custom(40,"return Dye*Light;",{"Dye":color,"Light":glow}),P.MP_EMISSIVE_COLOR)
    prop(custom(335,noise+"""
    float2 p=Loc.xy;
    return Paving>.5?(.22+.36*fn.val(p*.01)):.79;
    """,{"Loc":position,"Paving":pave},True),P.MP_ROUGHNESS)
    save()
