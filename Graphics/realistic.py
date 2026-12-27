"""Realistic profile. Reuse the textures, TAA and lighting passes of the port."""
from Menu.pb3_i18n import tr
from struct import pack_into, unpack_from
from .effects import add_constants, indirect_light, find_once, shadows, replace_once, taa, tonemap


def scale(b, version, dt, dr):
    # Defaults for NativeScale, ScaleFloor and ScaleTarget. Explicit user
    # preferences still take precedence and F10 stays available.
    beta = version != 'original'
    table = {'original': 0x1ca3580, '1.2.1 Beta': 0x1cbdfc0,
             '1.3 Beta': 0x1d487c0, '1.4 Beta': 0x1de1040}[version] - dr
    piso = table + (21 if beta else 19)*4
    if unpack_from('<3I', b, table) != (0, 1, 1) or unpack_from('<2I', b, piso) != (2, 0):
        raise ValueError(tr('Unknown video settings table', 'Tabela de vídeo desconhecida'))
    pack_into('<I', b, table+4, 0)
    pack_into('<2I', b, piso, 1, 0)  # pc_sync: 60+10*1 %, 30+15*0 fps.
    if beta:
        # This version sets two defaults in wmain.
        # Compatibility mode may still choose 60% and 30 FPS.
        i, j, jump = {'1.2.1 Beta': (0x4080f, 0x4087c, 0x94),
                      '1.3 Beta': (0x4529f, 0x4530c, 0x94),
                      '1.4 Beta': (0x4927d, 0x492e0, 0x9e)}[version]
        i, j = i-dt, j-dt
        if b[i:i+6] != bytes.fromhex('41 b8 03 00 00 00') or b[j:j+5] != bytes.fromhex('45 01 c0 eb')+bytes([jump]):
            raise ValueError(tr('Unrecognized video initialization', 'Inicialização de vídeo desconhecida'))
        pack_into('<I', b, i+2, 1)
        b[j:j+3] = bytes.fromhex('45 31 c0')  # xor r8d,r8d


def lighting(t, plus=False):
    # The Plus profile uses the four-tap cross from Quality.
    t = shadows(t, plus)
    t = add_constants(t, dict(ar=.095, polido=.13, aspero=.7, brilho=.18, perda=.055), """
%real_unidade = OpConstantComposite %v3float %float_1 %float_1 %float_1
%real_zero = OpConstantComposite %v3float %float_0 %float_0 %float_0""")
    ar = find_once(t, r'^OpStore %tAir_1 (%\d+)$')
    # T' = T - k*T*(1-T). Preserve sky color and visibility endpoints
    # while adding depth at intermediate distances.
    t = replace_once(t, ar[0]+'\n', f"""%real_t = OpExtInst %v3float %1 FClamp {ar[1]} %real_zero %real_unidade
%real_nevoa = OpFSub %v3float %real_unidade %real_t
%real_meio = OpFMul %v3float %real_t %real_nevoa
%real_dispersao = OpVectorTimesScalar %v3float %real_meio %gfx_ar
%real_ar = OpFSub %v3float %real_t %real_dispersao
OpStore %tAir_1 %real_ar
""")
    mat = find_once(t, r'^OpStore %specFresnel (%\d+)\n(%\d+) = OpLoad %v3float %diffuseAlbedo$')
    if plus:
        # At grazing angles transfer a fraction of the remaining diffuse
        # energy to specular. F' = F + (1-F)*k stays bounded per channel.
        specular = f"""%plus_g4 = OpFMul %float %real_g2 %real_g2
%plus_g5 = OpFMul %float %plus_g4 %real_g
%real_mascara = OpFMul %float %real_liso %plus_g5
%real_spec = OpFMul %float %real_mascara %gfx_brilho
%plus_remain = OpFSub %v3float %real_unidade {mat[1]}
%plus_transfer = OpVectorTimesScalar %v3float %plus_remain %real_spec
%real_f = OpFAdd %v3float {mat[1]} %plus_transfer"""
        diffuse = '%real_dif = OpFSub %float %float_1 %real_spec'
    else:
        specular = f"""%real_mascara = OpFMul %float %real_liso %real_g2
%real_spec = OpFMul %float %real_mascara %gfx_brilho
%real_fator = OpFAdd %float %float_1 %real_spec
%real_f = OpVectorTimesScalar %v3float {mat[1]} %real_fator"""
        diffuse = """%real_e = OpFMul %float %real_mascara %gfx_perda
%real_dif = OpFSub %float %float_1 %real_e"""
    # Increase grazing reflections on polished surfaces and reduce
    # the diffuse contribution in that region.
    return replace_once(t, mat[0], f"""%real_r = OpLoad %float %roughness
%real_rug = OpExtInst %float %1 SmoothStep %gfx_polido %gfx_aspero %real_r
%real_liso = OpFSub %float %float_1 %real_rug
%real_v = OpLoad %float %nDotV
%real_nv = OpExtInst %float %1 FClamp %real_v %float_0 %float_1
%real_g = OpFSub %float %float_1 %real_nv
%real_g2 = OpFMul %float %real_g %real_g
{specular}
%real_fresnel = OpExtInst %v3float %1 FClamp %real_f %real_zero %real_unidade
OpStore %specFresnel %real_fresnel
%real_d = OpLoad %v3float %diffuseAlbedo
{diffuse}
{mat[2]} = OpVectorTimesScalar %v3float %real_d %real_dif""")


def film(t):
    # Reuse selective sharpening and replace only the final SDR
    # treatment. Preserve the original brightness mapping and exposure.
    source = find_once(t, r'^OpStore %OUT_Colour (%\d+)$')[1]
    t = tonemap(t, False)
    inicio = t.index('%gfx_c = OpExtInst %v3float %1 FClamp ')
    fim = t.index('OpStore %OUT_Colour %gfx_sdr', inicio)
    t = t[:inicio] + f"""%real_rgb = OpExtInst %v3float %1 FMax {source} %gfx_preto
%real_r = OpCompositeExtract %float %real_rgb 0
%real_g = OpCompositeExtract %float %real_rgb 1
%real_b = OpCompositeExtract %float %real_rgb 2
%real_rg = OpExtInst %float %1 FMax %real_r %real_g
%real_pico = OpExtInst %float %1 FMax %real_rg %real_b
%real_excesso = OpFSub %float %real_pico %gfx_joelho
%real_x = OpExtInst %float %1 FMax %real_excesso %float_0
%real_x2 = OpFMul %float %real_x %real_x
%real_div = OpFAdd %float %real_x %gfx_margem
%real_d = OpExtInst %float %1 FMax %real_pico %gfx_joelho
%real_den = OpFMul %float %real_d %real_div
%real_perda = OpFDiv %float %real_x2 %real_den
%real_escala = OpFSub %float %float_1 %real_perda
%real_suave = OpVectorTimesScalar %v3float %real_rgb %real_escala
%real_y = OpDot %float %gfx_rec %real_suave
%real_luma = OpCompositeConstruct %v3float %real_y %real_y %real_y
%real_cor = OpFSub %v3float %real_suave %real_luma
%real_low = OpExtInst %float %1 SmoothStep %float_0 %gfx_baixa %real_y
%real_alta = OpExtInst %float %1 SmoothStep %gfx_alta %float_1 %real_y
%real_sombras = OpFSub %float %float_1 %real_low
%real_cr = OpFMul %float %real_sombras %gfx_escuro
%real_cl = OpFMul %float %real_alta %gfx_claro
%real_sat0 = OpFSub %float %gfx_saturacao %real_cr
%real_sat = OpFSub %float %real_sat0 %real_cl
%real_croma = OpVectorTimesScalar %v3float %real_cor %real_sat
%real_curva = OpExtInst %float %1 SmoothStep %float_0 %float_1 %real_y
%real_dy = OpFSub %float %real_curva %real_y
%real_contraste = OpFMul %float %real_dy %gfx_forca
%real_tom = OpFAdd %float %real_y %real_contraste
%real_base = OpCompositeConstruct %v3float %real_tom %real_tom %real_tom
%real_mix = OpFAdd %v3float %real_base %real_croma
%gfx_sdr = OpExtInst %v3float %1 FClamp %real_mix %gfx_preto %gfx_branco
""" + t[fim:]
    # Scaling all three channels together prevents hue shifts when
    # a single channel would otherwise clip early.
    return add_constants(t, dict(joelho=.865, margem=.135, baixa=.22, alta=.62,
                              escuro=.135, claro=.16, saturacao=1.03, forca=.095))


def apply(n, t, plus=False):
    if n == 'native_taa.spv':
        return taa(t, False)
    if n == 'TonemapLens_frag.spv':
        return film(t)
    if n.startswith('Light_Directional'):
        return lighting(t, plus)
    if n.startswith('IndirectPass_comp'):
        t = indirect_light(t, True)
        if plus:
            from .sampling import extra_ray
            return extra_ray(t)
        return t
    raise ValueError(n)
