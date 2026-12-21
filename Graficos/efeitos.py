"""Graphics passes for the PC port. Additional operations reuse bound resources."""
from Menu.pb3_i18n import tr
import re


def substituir(t, alvo, novo):
    if t.count(alvo) != 1:
        raise ValueError(tr('Missing or ambiguous instruction: ', 'Instrução ausente ou ambígua: ')+alvo)
    return t.replace(alvo, novo)


def localizar(t, padrao):
    resultados = list(re.finditer(padrao, t, re.M))
    if len(resultados) != 1:
        raise ValueError(tr('Missing or ambiguous pattern: ', 'Padrão ausente ou ambíguo: ')+padrao)
    return resultados[0]


def constantes(t, valores, extra=''):
    pos = re.search(r'^%\w+ = OpFunction ', t, re.M).start()
    texto = ''.join(f'%gfx_{k} = OpConstant %float {v}\n' for k, v in valores.items())
    return t[:pos]+texto+extra+'\n'+t[pos:]


CRUZ = """
%gfx_n = OpConstant %int -1
%gfx_p = OpConstant %int 1
%gfx_z = OpConstant %int 0
%gfx_min = OpConstantComposite %v2int %gfx_z %gfx_z
%gfx_o0 = OpConstantComposite %v2int %gfx_n %gfx_z
%gfx_o1 = OpConstantComposite %v2int %gfx_p %gfx_z
%gfx_o2 = OpConstantComposite %v2int %gfx_z %gfx_n
%gfx_o3 = OpConstantComposite %v2int %gfx_z %gfx_p
"""


def taa(t, q):
    # Keep TAA colors in square-root space so a single bright HDR
    # pixel cannot overwhelm nearby pixels in deep shadows.
    t = constantes(t, dict(piso=.11 if q else .135, espacial=.112 if q else .085,
                           relativo=.014, escuro=.00025, tres=3, resposta=.45), CRUZ)
    alvo = '%202 = OpExtInst %v3float %1 Sqrt %201'
    linhas = alvo+"""
%gfx_max = OpConvertFToS %v2int %184
%gfx_energia = OpDot %float %202 %202
%gfx_rel = OpFMul %float %gfx_energia %gfx_relativo
%gfx_k = OpFAdd %float %gfx_rel %gfx_escuro
"""
    soma = '%200'
    for j in range(4):
        # Clamp to this frame's render size. The GPU may have reserved
        # a larger texture than the current viewport needs.
        linhas += f"""
%gfx_xy{j} = OpIAdd %v2int %193 %gfx_o{j}
%gfx_uv{j} = OpExtInst %v2int %1 SClamp %gfx_xy{j} %gfx_min %gfx_max
%gfx_rgba{j} = OpImageFetch %v4float %197 %gfx_uv{j} Lod %int_0
%gfx_rgb{j} = OpVectorShuffle %v3float %gfx_rgba{j} %gfx_rgba{j} 0 1 2
%gfx_hdr{j} = OpExtInst %v3float %1 FClamp %gfx_rgb{j} %200 %133
%gfx_s{j} = OpExtInst %v3float %1 Sqrt %gfx_hdr{j}
%gfx_d{j} = OpFSub %v3float %gfx_s{j} %202
%gfx_e{j} = OpDot %float %gfx_d{j} %gfx_d{j}
%gfx_den{j} = OpFAdd %float %gfx_e{j} %gfx_k
%gfx_w{j} = OpFDiv %float %gfx_k %gfx_den{j}
%gfx_dif{j} = OpVectorTimesScalar %v3float %gfx_d{j} %gfx_w{j}
%gfx_soma{j} = OpFAdd %v3float {soma} %gfx_dif{j}
"""
        soma = f'%gfx_soma{j}'
    t = substituir(t, alvo, linhas+"""
%gfx_ajuste = OpVectorTimesScalar %v3float %gfx_soma3 %gfx_espacial
%gfx_limpo = OpFAdd %v3float %202 %gfx_ajuste""")
    t = substituir(t, '%272 = OpExtInst %float %1 FMax %270 %float_0_180000007',
                   '%272 = OpExtInst %float %1 FMax %270 %gfx_piso')
    # Reuse the reprojected, clamped history. Give the current frame
    # more weight when colors diverge, keeping history rejection intact.
    return substituir(t, """%355 = OpFSub %v3float %202 %480
%357 = OpVectorTimesScalar %v3float %355 %315""",
                       """%355 = OpFSub %v3float %gfx_limpo %480
%gfx_erro = OpDot %float %355 %355
%gfx_faixa = OpFMul %float %gfx_k %gfx_tres
%gfx_divisor = OpFAdd %float %gfx_erro %gfx_faixa
%gfx_mudou = OpFDiv %float %gfx_erro %gfx_divisor
%gfx_reagir = OpFMul %float %gfx_mudou %gfx_resposta
%gfx_restante = OpFSub %float %float_1 %315
%gfx_delta = OpFMul %float %gfx_restante %gfx_reagir
%gfx_peso = OpFAdd %float %315 %gfx_delta
%357 = OpVectorTimesScalar %v3float %355 %gfx_peso""")


def tonemap(t, q):
    # The earlier port measures luminance range. The beta uses relative
    # contrast. Preserve the halo limiter in each build.
    beta = 'OpStore %OUT_Colour %1048\n' in t
    if beta:
        alvo, base, sinal, saida = '%894 = OpVectorTimesScalar %v3float %831 %891', '%891', '%883', '%1048'
    else:
        alvo, base, sinal, saida = '%609 = OpVectorTimesScalar %v3float %585 %605', '%605', '%597', '%664'
    t = constantes(t, dict(ganho=.35 if q else .22, inicio=.035 if beta else .013,
                           fim=.26 if beta else .14, curva=.07 if q else .045,
                           cor=.022 if q else .015, r=.2126, g=.7152, b=.0722), """
%gfx_rec = OpConstantComposite %v3float %gfx_r %gfx_g %gfx_b
%gfx_preto = OpConstantComposite %v3float %float_0 %float_0 %float_0
%gfx_branco = OpConstantComposite %v3float %float_1 %float_1 %float_1""")
    t = substituir(t, alvo, f"""%gfx_borda = OpExtInst %float %1 SmoothStep %gfx_inicio %gfx_fim {sinal}
%gfx_aumento = OpFMul %float %gfx_borda %gfx_ganho
%gfx_fator = OpFAdd %float %float_1 %gfx_aumento
%gfx_nitidez = OpFMul %float {base} %gfx_fator
"""+alvo.replace(base,'%gfx_nitidez'))
    return substituir(t, 'OpStore %OUT_Colour '+saida, f"""%gfx_c = OpExtInst %v3float %1 FClamp {saida} %gfx_preto %gfx_branco
%gfx_s = OpExtInst %v3float %1 SmoothStep %gfx_preto %gfx_branco %gfx_c
%gfx_d = OpFSub %v3float %gfx_s %gfx_c
%gfx_dc = OpVectorTimesScalar %v3float %gfx_d %gfx_curva
%gfx_tom = OpFAdd %v3float %gfx_c %gfx_dc
%gfx_y = OpDot %float %gfx_rec %gfx_tom
%gfx_cinza = OpCompositeConstruct %v3float %gfx_y %gfx_y %gfx_y
%gfx_croma = OpFSub %v3float %gfx_tom %gfx_cinza
%gfx_sat = OpVectorTimesScalar %v3float %gfx_croma %gfx_cor
%gfx_final = OpFAdd %v3float %gfx_tom %gfx_sat
%gfx_sdr = OpExtInst %v3float %1 FClamp %gfx_final %gfx_preto %gfx_branco
OpStore %OUT_Colour %gfx_sdr""")


def indireta(t, q):
    t = constantes(t, dict(ruido=.55 if q else .70, vies=.38 if q else .22,
                           liso=.16, fosco=.68))
    ruido = localizar(t, r'^OpStore %ditherNoise (%\d+)$')
    t = substituir(t, ruido[0], f"""%gfx_dither = OpFMul %float {ruido[1]} %gfx_ruido
OpStore %ditherNoise %gfx_dither""")
    # Adjust environment detail only on smooth surfaces.
    # The distance selection and mid-map floor still apply.
    lod = localizar(t, r'^OpStore %param_12 (%\d+)\n(%\d+) = OpFunctionCall %float %EnvLodForRoughness_f1_ %param_12\nOpStore %specLod_1 \2$')
    return substituir(t, 'OpStore %specLod_1 '+lod[2], f"""%gfx_rug = OpExtInst %float %1 SmoothStep %gfx_liso %gfx_fosco {lod[1]}
%gfx_espelho = OpFSub %float %float_1 %gfx_rug
%gfx_bias = OpFMul %float %gfx_espelho %gfx_vies
%gfx_mip = OpFSub %float {lod[2]} %gfx_bias
%gfx_lod = OpExtInst %float %1 FMax %float_0 %gfx_mip
OpStore %specLod_1 %gfx_lod""")


def sombras(t, q):
    # Filter clamped visibility. Filtering the exponents directly
    # would let bright neighbors dominate contact shadows.
    linha = localizar(t, r'^(%\d+) = OpLoad %\d+ %U_ESMShadTex\n'
                         r'%\d+ = OpLoad %v4float %lightSpacePosESM\n'
                         r'(%\d+) = OpVectorShuffle %v2float %\d+ %\d+ 0 1\n'
                         r'%\d+ = OpImageSampleImplicitLod %v4float \1 \2$')
    vis = localizar(t, r'^(%\d+) = OpExtInst %float %1 Exp %\d+\n'
                       r'%\d+ = OpFMul %float %\d+ \1\nOpStore %esmVis %\d+\n'
                       r'(%\d+) = OpLoad %float %esmVis\n'
                       r'(%\d+) = OpExtInst %float %1 FClamp \2 %float_0 %float_1\n'
                       r'OpStore %esmVis \3$')
    if not 0 < vis.start()-linha.end() < 800 or '%float_16384' not in t[linha.end():vis.start()]:
        raise ValueError(tr('Unknown ESM shadow path', 'Caminho de sombras ESM desconhecido'))
    n = 4 if q else 2
    extra = CRUZ
    if not q:
        extra += """%gfx_diag0 = OpConstantComposite %v2int %gfx_n %gfx_n
%gfx_diag1 = OpConstantComposite %v2int %gfx_p %gfx_p
"""
    t = constantes(t, dict(centro=.60 if q else .80, lateral=.10), extra)
    trecho = f"""%gfx_centro_sat = OpExtInst %float %1 FClamp {vis[2]} %float_0 %float_1
%gfx_central = OpFMul %float %gfx_centro_sat %gfx_centro
%gfx_escala = OpFMul %float %float_16384 {vis[1]}
"""
    soma = '%gfx_central'
    for j in range(n):
        off = ('%gfx_o' if q else '%gfx_diag')+str(j)
        destino = vis[3] if j == n-1 else f'%gfx_soma{j}'
        trecho += f"""%gfx_amostra{j} = OpImageSampleImplicitLod %v4float {linha[1]} {linha[2]} ConstOffset {off}
%gfx_depth{j} = OpCompositeExtract %float %gfx_amostra{j} 0
%gfx_esm{j} = OpFMul %float %gfx_depth{j} %gfx_escala
%gfx_vis{j} = OpExtInst %float %1 FClamp %gfx_esm{j} %float_0 %float_1
%gfx_pond{j} = OpFMul %float %gfx_vis{j} %gfx_lateral
{destino} = OpFAdd %float {soma} %gfx_pond{j}
"""
        soma = destino
    return substituir(t, f'{vis[3]} = OpExtInst %float %1 FClamp {vis[2]} %float_0 %float_1\n', trecho)


def efeito(nome):
    if nome == 'native_taa.spv':
        return taa
    if nome == 'TonemapLens_frag.spv':
        return tonemap
    if nome.startswith('Light_Directional'):
        return sombras
    if nome.startswith('IndirectPass_comp'):
        return indireta
    return None
