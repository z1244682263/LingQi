"""UE material graphs for the old quarter. Generate only missing assets."""
import unreal as ue

lib=ue.MaterialEditingLibrary
assets=ue.EditorAssetLibrary
folder="/Game/LingQi/Materials"
def begin(name, sky=False):
    global mat
    path=folder+"/"+name
    if assets.does_asset_exist(path):
        return False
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

def perf(name):
    return node(ue.MaterialExpressionScalarParameter,-1000,230,parameter_name=name,default_value=0.)

if begin("M_Evening",True):
    view=node(ue.MaterialExpressionCameraVectorWS,-910,-200)
    time=node(ue.MaterialExpressionTime,-910,120)
    prop(custom(0,noise+"""
    float3 d=normalize(-Look.xyz);
    float2 uv=d.xy/(max(0.,d.z)+.185);
    float2 clouds=uv*1.32+float2(.009*T,0);
    float f=fn.fbm(clouds+fn.fbm(clouds*.81)*1.34);
    float veil=fn.fbm(clouds*3.5+f*.71);
    float high=smoothstep(.01,.47,d.z);
    float light=pow(saturate(.5+.5*d.x),4)*.44+.53;
    float3 base=lerp(float3(.41,.15,.67),float3(.019,.011,.075),high);
    float3 fog=float3(.27,.19,.52)*exp(-abs(d.z-.055)*6);
    float3 pearl=float3(.59,.47,.82)*pow(saturate(dot(d,normalize(float3(.96,.23,.2)))),10);
    float3 color=(base+pearl)*(.36+f*f*1.29+veil*.20)+fog;
    color=lerp(color,float3(.022,.02,.092),smoothstep(.5,.78,.71*f+.37*veil)*.86*smoothstep(.05,.26,d.z));
    return color*light;
    """,{"Look":view,"T":time}),P.MP_EMISSIVE_COLOR)
    save()

if begin("M_TideGate"):
    mat.set_editor_property("two_sided",True)
    mat.set_editor_property("shading_model",ue.MaterialShadingModel.MSM_UNLIT)
    mat.set_editor_property("blend_mode",ue.BlendMode.BLEND_MASKED)
    pos=node(ue.MaterialExpressionWorldPosition,-980,-310)
    tm=node(ue.MaterialExpressionTime,-980,-45)
    radius=perf("Opening")
    links={"Loc":pos,"T":tm,"OpenGate":radius}
    defs=noise+"""
    float2 p=Loc.yz;
    float w=abs(p.x);
    float2 wave=p*float2(.034,.015)+float2(.7*T,2.7*T);
    float ripple=fn.val(wave*.6);
    float dist=length(float2(p.x,p.y-122))-OpenGate+17*ripple;
    float edge=(w<365)?min(min(p.y,530-p.y),365-w):min(min(p.y,389-p.y),86-abs(w-592));
    float width=min(edge,abs(dist));
    """
    prop(custom(-190,defs+"""
    float foam=fn.fbm(wave+float2(1.28*ripple,T*.8));
    float mist=fn.fbm(p*.009+float2(.067*T,.27*T)+.5*ripple);
    float streak=fn.val(float2(p.x*.48+3*foam,p.y*.042+T*8));
    float3 tint=lerp(float3(.002,.011,.032),float3(.004,.136,.175),smoothstep(.1,.89,mist+foam*.22));
    float filament=pow(saturate(.7*streak+.5*foam),5.5);
    float rim=exp(-max(0.,width-2)*.18)*(1.28+2*foam)+exp(-width*.033)*.44;
    return tint*(.28+foam*1.14)+float3(.15,.92,1.08)*(rim*(.24+.91*streak)+filament*.28);
    """,links),P.MP_EMISSIVE_COLOR)
    prop(custom(200,defs+"return step(0.,dist);",links,True),P.MP_OPACITY_MASK)
    save()

if begin("M_RainRoad"):
    pos=node(ue.MaterialExpressionWorldPosition,-950,-320)
    view=node(ue.MaterialExpressionCameraVectorWS,-950,70)
    da=noise+"""
    float2 p=Loc.xy+float2(.437,.12)*Loc.z;
    float wet=fn.val(p*.0027)*.53+fn.val(p*.011)*.34+fn.val(p*.076)*.13;
    float puddle=smoothstep(.61,.646,wet);
    float grit=fn.val(p*.20)*.45+.55*fn.val(p*.67);
    float top=smoothstep(900.,1600.,Loc.z);
    """
    prop(custom(-270,da+"""
    float tone=.66*grit+.5*fn.val(p*.011)+.3;
    float3 dye=lerp(float3(.105,.154,.147),float3(.135,.124,.168),top);
    return dye*tone*(1.-.71*puddle);
    """,{"Loc":pos}),P.MP_BASE_COLOR)
    prop(custom(95,da+"return lerp(.71,.129,puddle)-.14*grit;",{"Loc":pos},True),P.MP_ROUGHNESS)
    prop(custom(340,da+"""
    float grazing=pow(1.-abs(Look.z),2);
    float shine=puddle*grazing*(.54+.65*grit);
    return lerp(float3(.003,.034,.036),float3(.012,.01,.032),top)+
        shine*lerp(float3(.04,.202,.233),float3(.16,.113,.29),top);
    """,{"Loc":pos,"Look":view}),P.MP_EMISSIVE_COLOR)
    save()

if begin("M_Tenement"):
    pos=node(ue.MaterialExpressionWorldPosition,-900,-200)
    color=node(ue.MaterialExpressionVectorParameter,-900,20,parameter_name="Dye",default_value=ue.LinearColor(.12,.16,.18,1))
    prop(custom(-180,noise+"""
    float2 wall=float2(Loc.x+Loc.y,Loc.z);
    float2 band=wall/float2(47.,21.);
    band.x+=.5*fmod(floor(band.y),2.);
    float seam=smoothstep(.451,.495,max(abs(frac(band)-.5).x,abs(frac(band)-.5).y));
    float age=fn.val(wall*float2(.018,.003));
    float patina=fn.val(wall*.28)*.23+fn.val(wall*.026)*.25+age*.29;
    return Dye*(.46+patina-.13*seam)*lerp(.34,1.,smoothstep(0.,85.,Loc.z));
    """,{"Loc":pos,"Dye":color}),P.MP_BASE_COLOR)
    prop(custom(100,"return Dye*.064;",{"Dye":color}),P.MP_EMISSIVE_COLOR)
    prop(node(ue.MaterialExpressionConstant,-420,340,r=.88),P.MP_ROUGHNESS)
    save()
