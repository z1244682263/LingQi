from pathlib import Path
s=Path(__file__).with_name('QuarterMaterials.py').read_text(encoding='utf8')
s=s.split('if begin("M_Tenement"')[0]
s=s[:s.index('if begin("M_TideGate"')]+s[s.index('if begin("M_RainRoad"'):]
s=s.replace('if begin("M_Evening"',"""folder='/Game/RakshasaStreet/Materials'
if begin("M_Vesper" """).replace('M_RainRoad','M_Silt')
s=s.replace('return color*light;',"""float storm=fn.fbm(clouds*2.03+f*1.45);
    float rim=smoothstep(.24,.77,storm+.18*veil);
    return color*float3(.52,.42,.69)*light*(.14+.38*rim)+float3(.018,.012,.045);""")
s=s.replace('.61,.646','.57,.72').replace('.54+.65*grit','.12+.29*grit').replace('float3(.003,.034,.036)','float3(.002,.012,.014)').replace('.71,.129','.86,.38')
s=s.replace('return dye*tone*(1.-.71*puddle);',"""float2 slab=p/float2(83,54);
    slab.x+=floor(slab.y)*.5;
    float2 uv=abs(frac(slab)-.5);
    float seam=smoothstep(.464,.495,max(uv.x,uv.y)+.025*(grit-.5));
    float stain=fn.fbm(p*.022);
    float soil=top*(1.-smoothstep(330.,774.,length(Loc.xy-float2(16791,-531))+stain*250.));
    float3 tint=lerp(dye,float3(.059,.039,.034),soil);
    return tint*(tone*.72+stain*.51)*(.87-.49*puddle)*(1.-top*.49*seam+top*(fn.val(floor(slab))-.5)*.33);""")
s=s.replace('M_Vesper','M_Horizon').replace('max(0.,d.z)+.185','max(-.13,d.z)+.185')
s=s.replace('return color*float3','float3 zenith=color*float3')
s=s.replace('float3(.018,.012,.045);','float3(.018,.012,.045); return lerp(float3(.042,.066,.163),zenith,smoothstep(-.092,.078,d.z));')
exec(s)
