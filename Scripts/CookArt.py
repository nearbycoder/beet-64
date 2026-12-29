"""Run in UE 5.9's Python commandlet. The saved assets ship with the project."""
import unreal as u

assets = u.AssetToolsHelpers.get_asset_tools()
editor = u.MaterialEditingLibrary
library = u.EditorAssetLibrary
prop = u.MaterialProperty


def expr(cls, x, y, **kwargs):
    e = editor.create_material_expression(mat, getattr(u, "MaterialExpression" + cls), x, y)
    for key, value in kwargs.items():
        e.set_editor_property(key, value)
    return e


def shader(description, code, feeds, target, y):
    names = []
    for name in feeds:
        inp = u.CustomInput()
        inp.set_editor_property("input_name", name)
        names.append(inp)
    e = expr("Custom", -480, y, description=description, code=code,
             output_type=u.CustomMaterialOutputType.CMOT_FLOAT3, inputs=names)
    for key, (node, socket) in feeds.items():
        if not editor.connect_material_expressions(node, socket, e, key):
            raise ValueError("Bad connection to " + key)
    assert editor.connect_material_property(e, "", target)


for name in ["M_Orchard", "M_Thicket", "M_Skin", "M_Glow", "M_Sky", "M_Dapple", "M_Picture"]:
    path = "/Game/Art/" + name
    if library.does_asset_exist(path):
        mat = library.load_asset(path)
        editor.delete_all_material_expressions(mat)
    else:
        mat = assets.create_asset(name, "/Game/Art", u.Material, u.MaterialFactoryNew())
    if name == "M_Skin":
        mat.set_editor_property("shading_model", u.MaterialShadingModel.MSM_SUBSURFACE)
        mat.set_editor_property("two_sided", True)
    elif name == "M_Thicket":
        mat.set_editor_property("blend_mode", u.BlendMode.BLEND_MASKED)
        mat.set_editor_property("opacity_mask_clip_value", .5)
    elif name != "M_Orchard":
        mat.set_editor_property("shading_model", u.MaterialShadingModel.MSM_UNLIT)
        mat.set_editor_property("two_sided", True)
    v = expr("VertexColor", -1350, -300)
    if name in ("M_Orchard", "M_Thicket", "M_Skin"):
        # Packed normals, roughness, and AO use the same deterministic surface
        # coordinates as the albedo. Only the lagoon's normals move with time.
        skin=name=="M_Skin"
        def sample(key, y, uv=None):
            node=expr("TextureSampleParameter2D",-1510,y,parameter_name=key,
                      texture=library.load_asset("/Engine/EngineResources/WhiteSquareTexture"))
            if uv:
                assert editor.connect_material_expressions(uv,"",node,"UVs")
            return node
        grain=sample("Grain",180)
        relief=sample("Surface",495)
        drift=expr("Panner",-1900,1210,speed_x=.025,speed_y=-.019)
        waves=sample("Surface",1170,drift)
        sun_uv=expr("TextureCoordinate",-2270,1560,u_tiling=1.56,v_tiling=1.56)
        flow=expr("Panner",-1900,1550,speed_x=-.032,speed_y=.042)
        assert editor.connect_material_expressions(sun_uv,"",flow,"Coordinate")
        light=sample("Grain",1560,flow)
        shimmer=sample("Grain",1890,drift)
        micro={"Kind":(v,"A"),"Relief":(relief,""),"Ripple":(waves,"")}
        shader("Tangent normals", """
float2 xy=Relief.rg*2-1;
float2 r=Ripple.rg*2-1;
xy=Kind<.15 ? .32*r+.14*xy : xy*(Kind<.41?.68:Kind<.7?.19:.108);
return normalize(float3(xy,1));
""" if not skin else "return normalize(float3((Relief.rg-.5)*.063,1));",micro,prop.MP_NORMAL,745)
        shader("Roughness map", """
float r=Kind<.15 ? .109+Ripple.b*.125 : Kind<.41 ? .54+Relief.b*.42 : Kind<.7 ? .62+Relief.b*.32 : .39+Relief.b*.45;
return r.xxx;
""" if not skin else "return (.31+Relief.b*.29).xxx;",micro,prop.MP_ROUGHNESS,963)
        shader("Micro occlusion","return lerp(1.,Cavity,Kind<.15?.10:Kind<.41?.79:Kind<.71?.26:.17).xxx;",
               {"Cavity":(relief,"A"),"Kind":(v,"A")},prop.MP_AMBIENT_OCCLUSION,1169)
        shader("Specular","return (Kind<.15?.83:.24).xxx;",{"Kind":(v,"A")},prop.MP_SPECULAR,1330)
        feeds = {"Pigment": (v, ""), "Kind": (v, "A"), "DepthCm": (expr("PixelDepth", -1400, -20), ""),
                 "Ink":(grain,""),"Cavity":(relief,"A"),"WaveA":(light,"B"),"WaveB":(shimmer,"B"),
                 "PositionWS":(expr("WorldPosition",-1420,2130),"")}
        base = """
float haze = smoothstep(3900, 16900, DepthCm);
float3 col = pow(max(0.001, Pigment.rgb), 2.2);
float pattern = Kind < .15 ? .53*WaveA+.47*WaveB : Kind < .4 ? Ink.g : Kind < .75 ? Ink.r : .46+.06*Ink.g;
float caustic = smoothstep(.516,.75,WaveA*.58+WaveB*.42);
col *= 1 + (pattern - .5) * (Kind < .15 ? .97 : .43);
col *= lerp(1.,Cavity,Kind < .15 ? .0 : Kind < .41 ? .51 : Kind < .75 ? .12 : .054);
col *= 1 + smoothstep(0.,95.,-PositionWS.z-143.)*caustic*.59;
"""
        shader("Sunlight", base + """
return col * (1-haze) * .84;
""", feeds, prop.MP_BASE_COLOR, -390)
        feeds.update({"Horizon": (expr("VectorParameter", -980, 550, parameter_name="Horizon",
                                  default_value=u.LinearColor(.56, .85, 1., 1.)), ""),
                      "Nrm": (expr("PixelNormalWS", -930, 820), ""),
                      "ViewDir": (expr("CameraVectorWS", -930, 1030), "")})
        shader("Fresnel, water caustics and sky fill", base + """
float sky = saturate(Nrm.z * .5 + .5);
float rim = pow(1-saturate(dot(Nrm, ViewDir)), 3.5) * sky;
float3 fill = col * lerp(float3(.235,.155,.29),float3(.48,.56,.70),sky);
fill += rim * (.058 + col * .37);
float sheen = saturate(dot(Nrm,normalize(ViewDir + float3(-.54,-.32,.78))));
if(Kind>.90) fill += .053*pow(sheen,32);
if(Kind<.15) fill+=float3(.19,.58,.63)*caustic;
return lerp(fill, Horizon.rgb, haze * .82);
""", feeds, prop.MP_EMISSIVE_COLOR, 20)
        if name == "M_Thicket":
            visibility={"Point":feeds["PositionWS"]}
            for k,y in [("Observer",2450),("Sprout",2700)]:
                visibility[k]=(expr("VectorParameter",-1450,y,parameter_name=k,
                                    default_value=u.LinearColor(0.,0.,0.,1.)), "")
            shader("Clear the view of Beet through near foliage", """
float3 segment=Sprout-Observer;
float len2=dot(segment,segment);
float t=dot(Point-Observer,segment)/max(1.,len2);
float3 closest=Observer+saturate(t)*segment;
float radius=lerp(147.,89.,saturate(t));
float edge=smoothstep(.62,1.16,length(Point-closest)/radius);
float behind=smoothstep(-19.,21.,(t-1.)*sqrt(len2));
float opacity=len2<25. || t<0. ? 1. : max(edge,behind);
float2 pixel=floor(Parameters.SvPosition.xy);
float stipple=frac(52.982*frac(dot(pixel,float2(.06711056,.00583715))));
return (opacity-stipple+.5).xxx;
""",visibility,prop.MP_OPACITY_MASK,2030)
        if skin:
            shader("Soft light through leaves and beet skin",
                   "return pow(max(Pigment.rgb,.001),1.66)*float3(.58,.56,.39);",
                   {"Pigment":(v,"")},prop.MP_SUBSURFACE_COLOR,1601)
            assert editor.connect_material_property(expr("Constant",-340,1822,r=.74),"",prop.MP_OPACITY)
    elif name=="M_Picture":
        props = {}
        for key, node in [("St",expr("TextureCoordinate",-1810,250)),
                          ("Clock",expr("Time",-1810,510)),
                          ("Pulse",expr("ScalarParameter",-1810,740,parameter_name="Pulse",default_value=.13))]:
            inp = u.CustomInput()
            inp.set_editor_property("input_name", key)
            props[key] = (node,inp)
        warp = expr("Custom",-1420,240,description="Canvas ripples",
             output_type=u.CustomMaterialOutputType.CMOT_FLOAT2,inputs=[i[1] for i in props.values()],
             code="""float2 d=St-.5;
float r=length(d*float2(1.78,1));
return saturate(St+d*sin(r*32-Clock*5)*.019*Pulse + Pulse*.006*float2(sin(St.y*12+Clock*2),cos(St.x*11+Clock*3)));""")
        for key,(node,_) in props.items():
            assert editor.connect_material_expressions(node,"",warp,key)
        pic = expr("TextureSampleParameter2D",-930,200,parameter_name="Artwork",
                   texture=library.load_asset("/Engine/EngineResources/WhiteSquareTexture"))
        assert editor.connect_material_expressions(warp,"",pic,"UVs")
        live = expr("TextureSampleParameter2D",-930,540,parameter_name="Preview",
                    texture=library.load_asset("/Engine/EngineResources/WhiteSquareTexture"))
        assert editor.connect_material_expressions(warp,"",live,"UVs")
        fade = expr("ScalarParameter",-930,860,parameter_name="Blend",default_value=0.0)
        shader("Glazed paint to live scene", """
float3 painted = pow(max(Photo.rgb,.002),1.14)*1.48;
// Open the portal as a circle of liquid gold. There is never a full
// double exposure of the oil painting and the moving camera.
float radial=length((Uv-.5)*float2(1.77778,1.));
float distance=Amount*1.20-.09-radial;
float mask=smoothstep(-.062,.062,distance);
float edge=1.-smoothstep(.003,.062,abs(distance));
return lerp(painted, Camera.rgb, mask) + edge*float3(.78,.49,.16);
""", {"Photo":(pic,""),"Camera":(live,""),"Amount":(fade,""),"Uv":(warp,"")},prop.MP_EMISSIVE_COLOR,0)
    else:
        shader("Stained glass" if name=="M_Glow" else "Paint",
               "return pow(max(0.001,Pigment.rgb),2.2)*3.22;" if name=="M_Glow" else "return pow(max(0.001, Pigment.rgb), 2.2)*1.22;",
               {"Pigment": (v, "")}, prop.MP_EMISSIVE_COLOR, -100)
        if name == "M_Dapple":
            mat.set_editor_property("blend_mode", u.BlendMode.BLEND_TRANSLUCENT)
            assert editor.connect_material_property(v, "A", prop.MP_OPACITY)
    editor.recompile_material(mat)
    library.save_loaded_asset(mat, False)
    u.log("Wrote " + path)

if not library.does_asset_exist("/Game/Orchard"):
    level = assets.create_asset("Orchard", "/Game", u.World, u.WorldFactory())
    if not level or not library.save_loaded_asset(level, False):
        raise RuntimeError("Could not save the Orchard map")
