"""Perfil Realista. Reaproveita as texturas, o TAA e os passes de luz do porte."""
from struct import pack_into, unpack_from
from .efeitos import constantes, indireta, localizar, sombras, substituir, taa, tonemap


def escala(b, beta, dt, dr):
    # Defaults de NativeScale, ScaleFloor e ScaleTarget. O jogo continua
    # lendo as opções explícitas do usuário e o F10 permanece disponível.
    tabela = (0x1cbdfc0 if beta else 0x1ca3580) - dr
    piso = tabela + (21 if beta else 19)*4
    if unpack_from('<3I', b, tabela) != (0, 1, 1) or unpack_from('<2I', b, piso) != (2, 0):
        raise ValueError('Tabela de vídeo desconhecida')
    pack_into('<I', b, tabela+4, 0)
    pack_into('<2I', b, piso, 1, 0)  # pc_sync: 60+10*1 %, 30+15*0 fps.
    if beta:
        # Nesta versão dois valores padrão vêm de instruções em wmain.
        # O modo de compatibilidade continua livre para preferir 60% e 30 fps.
        i, j = 0x4080f-dt, 0x4087c-dt
        if b[i:i+6] != bytes.fromhex('41 b8 03 00 00 00') or b[j:j+5] != bytes.fromhex('45 01 c0 eb 94'):
            raise ValueError('Inicialização de vídeo desconhecida')
        pack_into('<I', b, i+2, 1)
        b[j:j+3] = bytes.fromhex('45 31 c0')  # xor r8d,r8d


def luz(t):
    # Duas leituras adicionais do mapa ESM, como no Equilibrado. A aparência
    # dos materiais e a perspectiva atmosférica não exigem novas texturas.
    t = sombras(t, False)
    t = constantes(t, dict(ar=.095, polido=.13, aspero=.7, brilho=.18, perda=.055), """
%real_unidade = OpConstantComposite %v3float %float_1 %float_1 %float_1
%real_zero = OpConstantComposite %v3float %float_0 %float_0 %float_0""")
    ar = localizar(t, r'^OpStore %tAir_1 (%\d+)$')
    # T' = T - k*T*(1-T). Mantém a cor física do céu e os extremos de
    # visibilidade, com mais profundidade em planos distantes intermediários.
    t = substituir(t, ar[0]+'\n', f"""%real_t = OpExtInst %v3float %1 FClamp {ar[1]} %real_zero %real_unidade
%real_nevoa = OpFSub %v3float %real_unidade %real_t
%real_meio = OpFMul %v3float %real_t %real_nevoa
%real_dispersao = OpVectorTimesScalar %v3float %real_meio %gfx_ar
%real_ar = OpFSub %v3float %real_t %real_dispersao
OpStore %tAir_1 %real_ar
""")
    mat = localizar(t, r'^OpStore %specFresnel (%\d+)\n(%\d+) = OpLoad %v3float %diffuseAlbedo$')
    # Aumentar reflexo principalmente em ângulos rasantes de superfícies
    # polidas, atenuando o componente difuso nessa mesma região.
    return substituir(t, mat[0], f"""%real_r = OpLoad %float %roughness
%real_rug = OpExtInst %float %1 SmoothStep %gfx_polido %gfx_aspero %real_r
%real_liso = OpFSub %float %float_1 %real_rug
%real_v = OpLoad %float %nDotV
%real_nv = OpExtInst %float %1 FClamp %real_v %float_0 %float_1
%real_g = OpFSub %float %float_1 %real_nv
%real_g2 = OpFMul %float %real_g %real_g
%real_mascara = OpFMul %float %real_liso %real_g2
%real_spec = OpFMul %float %real_mascara %gfx_brilho
%real_fator = OpFAdd %float %float_1 %real_spec
%real_f = OpVectorTimesScalar %v3float {mat[1]} %real_fator
%real_fresnel = OpExtInst %v3float %1 FClamp %real_f %real_zero %real_unidade
OpStore %specFresnel %real_fresnel
%real_d = OpLoad %v3float %diffuseAlbedo
%real_e = OpFMul %float %real_mascara %gfx_perda
%real_dif = OpFSub %float %float_1 %real_e
{mat[2]} = OpVectorTimesScalar %v3float %real_d %real_dif""")


def filme(t):
    # Usar a nitidez seletiva já existente e substituir somente o tratamento
    # SDR final. O mapeamento de brilho original e a exposição são preservados.
    fonte = localizar(t, r'^OpStore %OUT_Colour (%\d+)$')[1]
    t = tonemap(t, False)
    inicio = t.index('%gfx_c = OpExtInst %v3float %1 FClamp ')
    fim = t.index('OpStore %OUT_Colour %gfx_sdr', inicio)
    t = t[:inicio] + f"""%real_rgb = OpExtInst %v3float %1 FMax {fonte} %gfx_preto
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
    # O mesmo multiplicador nos três canais evita que as áreas brilhantes
    # mudem de matiz pela saturação prematura de um único canal.
    return constantes(t, dict(joelho=.865, margem=.135, baixa=.22, alta=.62,
                              escuro=.135, claro=.16, saturacao=1.03, forca=.095))


def aplicar(n, t):
    if n == 'native_taa.spv':
        return taa(t, False)
    if n == 'TonemapLens_frag.spv':
        return filme(t)
    if n.startswith('Light_Directional'):
        return luz(t)
    if n.startswith('IndirectPass_comp'):
        return indireta(t, True)
    raise ValueError(n)
