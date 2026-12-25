from pathlib import Path
s=Path(__file__).with_name('QuarterMaterials.py').read_text(encoding='utf8')
exec(s.split('if begin("M_Evening"')[0])
folder='/Game/RakshasaStreet/Materials'
if begin("M_Patina"):
 pos=node(ue.MaterialExpressionWorldPosition,-950,-320)
 color=node(ue.MaterialExpressionVectorParameter,-950,20,parameter_name='Dye',default_value=ue.LinearColor(.15,.15,.15,1))
 code=noise+"""
 float2 wall=float2(Loc.x+Loc.y,Loc.z);
 float h=Loc.z-1600*step(15800,Loc.x);
 float2 band=wall/float2(47.,21.);
 band.x+=.5*fmod(floor(band.y),2.);
 float seam=smoothstep(.451,.495,max(abs(frac(band)-.5).x,abs(frac(band)-.5).y));
 float rain=fn.fbm(wall*float2(.032,.004));
 float plaster=fn.fbm(wall*.021);
 float grain=fn.val(wall*.65);
 float salt=smoothstep(.53,.695,plaster*.54+grain*.17+rain*.29);
 float damage=max(1.-smoothstep(50.,260.,h+95*(rain-.6)),smoothstep(600.,765.,h));
 float grime=damage*rain+.47*salt;
 """
 prop(custom(-180,code+"""
 float tone=.56+.43*plaster+.25*grain-.62*grime;
 return Dye*max(.19,tone-.16*seam)*lerp(float3(1,1,1),float3(.56,.48,.34),saturate(grime));
 """,{'Loc':pos,'Dye':color}),P.MP_BASE_COLOR)
 prop(custom(90,code+'return Dye*.043*(1.-.72*grime);',{'Loc':pos,'Dye':color}),P.MP_EMISSIVE_COLOR)
 prop(node(ue.MaterialExpressionConstant,-420,320,r=.94),P.MP_ROUGHNESS)
 save()
gate='if begin("M_Veil"):'+s.split('if begin("M_TideGate"):')[1].split('if begin("M_RainRoad")')[0]
exec(gate.replace('BLEND_MASKED','BLEND_TRANSLUCENT').replace('return step(0.,dist);','return step(0.,dist)*saturate(.22+.38*ripple+exp(-width*.045));').replace('MP_OPACITY_MASK','MP_OPACITY'))