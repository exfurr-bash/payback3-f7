"""Add one environment ray to the existing two-sample indirect pass."""
import re

from Menu.pb3_i18n import tr
from .effects import add_constants, find_once, replace_once


def _normalize(t, counter, result, numerator):
    # The stock selector only supports counts 1 and 2. The game's
    # no-diffuse fallback sets the count to 1. Specular has a >0 guard.
    m = find_once(t, rf'^(%\d+) = OpLoad %float %{counter}\n'
                     r'(%\d+) = OpFOrdGreaterThan %bool \1 %float_1\n'
                     r'(%\d+) = OpSelect %float \2 %float_[\w]+ %float_[\w]+\n'
                     rf'OpStore %{result} \3$')
    return replace_once(t, m[0], f"""{m[1]} = OpLoad %float %{counter}
{m[3]} = OpFDiv %float {numerator} {m[1]}
OpStore %{result} {m[3]}""")


def extra_ray(t):
    # Reuse the original direction sampler, screen/environment march, hit
    # distance and SH accumulators. Only rename SSA IDs defined inside the
    # second sample, including its branch labels. All resources stay shared.
    start = find_once(t, r'^(%\d+) = OpLoad %v4float %noiseBase\n'
                         r'(%\d+) = OpVectorShuffle %v4float \1 \1 3 2 1 0\n'
                         r'OpStore %noise_0 \2\n'
                         r'%\d+ = OpAccessChain %_ptr_Function_float %noise_0 %uint_3\n'
                         r'%\d+ = OpLoad %float %\d+\n'
                         r'%\d+ = OpLoad %float %reflectProp\n'
                         r'%\d+ = OpFMul %float %float_2 %\d+\n'
                         r'%\d+ = OpExtInst %float %1 FMin %float_1 %\d+\n'
                         r'%\d+ = OpFOrdLessThanEqual %bool %\d+ %\d+\n'
                         r'OpStore %isSpec_0 %\d+\n')
    end = find_once(t, r'^(%\d+) = OpLoad %float %numDiffuse\n'
                       r'%\d+ = OpFOrdEqual %bool \1 %float_0$')
    body = t[start.end():end.start()]
    for token in ('OpFunctionCall %v3float %MakeSampleDir_', 'OpFunctionCall %v3float %traceScreenSpaceRay_Env_',
                  'OpStore %numSpec ', 'OpStore %numDiffuse ', 'OpStore %indirectSHTex_R ',
                  'OpStore %indirectSHTex_G ', 'OpStore %indirectSHTex_B '):
        if body.count(token) != 1:
            raise ValueError(tr('Unexpected indirect sample structure in ',
                                'Estrutura de luz indireta inesperada em ') + token)
    ids = set(re.findall(r'^(%\d+) = ', body, re.M))
    third = re.sub(r'%\d+\b', lambda m: '%plus_s'+m[0][1:] if m[0] in ids else m[0], body)
    # Shift the four noise dimensions on the unit torus. The original
    # stratified pair already contributes 2*p specular rays in expectation.
    # The third trial therefore uses p directly. Restore the dither input.
    extra = f"""%plus_offset = OpFAdd %v4float {start[1]} %plus_shift
%plus_noise = OpExtInst %v4float %1 Fract %plus_offset
OpStore %noise_0 %plus_noise
%plus_random = OpCompositeExtract %float %plus_noise 3
%plus_p = OpLoad %float %reflectProp
%plus_spec = OpFOrdLessThan %bool %plus_random %plus_p
OpStore %isSpec_0 %plus_spec
{third}OpStore %noise_0 {start[2]}
"""
    t = t[:end.start()] + extra + t[end.start():]
    t = _normalize(t, 'numDiffuse', 'shScale', '%float_0_5')
    t = _normalize(t, 'numSpec', 'invNumSpec', '%float_1')
    # One finer bisection only on hits where the original accurate march
    # is enabled. Keep its six-iteration cap and early exits.
    m = find_once(t, r'^(%\d+) = OpFDiv %float (%\d+) (%\d+)\n'
                     r'(%\d+) = OpExtInst %float %1 Log2 \1\n'
                     r'(%\d+) = OpExtInst %float %1 Ceil \4\n'
                     r'%\d+ = OpExtInst %float %1 FClamp \5 %float_0 %float_6$')
    t = replace_once(t, m[0], m[0].replace(
        f'{m[4]} = OpExtInst %float %1 Log2 {m[1]}',
        f'%plus_ratio = OpFMul %float {m[1]} %float_2\n{m[4]} = OpExtInst %float %1 Log2 %plus_ratio'))
    return add_constants(t, dict(turn=.381966011, jitter=.618033989),
                         '%plus_shift = OpConstantComposite %v4float %float_0_5 %gfx_turn %gfx_jitter %float_0_5')
