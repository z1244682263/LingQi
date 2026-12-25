"""Build non-destructive UE environment master materials."""
from pathlib import Path
exec(Path(__file__).with_name("QuarterMaterials.py").read_text(encoding='utf8').split('if begin("M_Evening"')[0])
folder='/Game/RakshasaStreet/Materials'
for name in ['M_Furrow','M_Weather','M_Elm']:
 if not begin(name):continue
 pos=node(ue.MaterialExpressionWorldPosition,-970,-450)
 if name=='M_Furrow': dye=node(ue.MaterialExpressionVertexColor,-970,-230)
 else: dye=node(ue.MaterialExpressionVectorParameter,-970,-230,parameter_name='Dye',default_value=ue.LinearColor(.15,.15,.15,1))
 glow=node(ue.MaterialExpressionScalarParameter,-970,40,parameter_name='Radiance',default_value=0.)
 wood=name!='M_Weather'
 code=noise+"""
 float2 st=float2(Loc.y+Loc.x*.757,Loc.z+.37*Loc.x);
 float rain=fn.fbm(st*.013);
 float2 grain=st*float2(.28,.027);
 grain.x+=3.2*fn.val(st*.027)+.55*fn.val(st*.13)+.13*fn.val(st*.51);
 float vein=fn.fbm(grain);
 float pit=fn.val(st*.7);
 float ridges=smoothstep(.33,.5,vein);
 float grainline=smoothstep(.06,.5,abs(frac(grain.x*1.73+vein)-.5));
 """
 if name=='M_Elm':code=code.replace('.28,.027','.91,.103')
 h='(.46*ridges+.35*vein+.08*pit+.11*grainline)' if wood else '(.53*fn.val(st*.16)+.23*pit+.24*rain)'
 code+='float relief='+h+';\n'
 prop(custom(-410,code+"""
 float tone=.16+.82*relief+.32*rain;
 float salt=smoothstep(.71,.87,pit*.54+rain*.46);
 return Dye.rgb*tone+salt*float3(.033,.028,.021);
 """,{'Loc':pos,'Dye':dye}),P.MP_BASE_COLOR)
 prop(custom(-80,code+'return saturate(.96-.23*relief+.08*rain);',{'Loc':pos},True),P.MP_ROUGHNESS)
 prop(custom(120,code+'return .47+.53*relief;',{'Loc':pos},True),P.MP_AMBIENT_OCCLUSION)
 prop(custom(360,code+"""
 float2 deriv=float2(ddx(relief),ddy(relief));
 float2 sz=max(float2(length(ddx(st)),length(ddy(st))),float2(.08,.08));
 return normalize(float3(-deriv/sz*1.65,1));
 """,{'Loc':pos}),P.MP_NORMAL)
 prop(custom(605,'return Dye.rgb*Glow;',{'Dye':dye,'Glow':glow}),P.MP_EMISSIVE_COLOR)
 save()

