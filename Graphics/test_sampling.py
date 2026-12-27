"""Check lighting and temporal filtering using a supported local executable."""
from hashlib import sha256
from pathlib import Path
import re
import subprocess
import sys

from .generate import PROFILES, compile_module, find_modules
from Menu.build import BUILDS


def disassemble(code):
    return subprocess.check_output(['spirv-dis', '--no-indent', '-'], input=code).decode()


def check_taa(blob, version):
    original = disassemble(blob)
    checks = ('OpIsNan ', 'OpIsInf ', 'OpBranchConditional ', 'OpSelectionMerge ',
              'OpStore %OUT_History ', 'OpStore %OUT_Reject ')
    if version == '1.4 Beta':
        assert original.count('OpIsNan ') == original.count('OpIsInf ') == 2
    for profile in PROFILES:
        result = disassemble(compile_module('native_taa.spv', blob, profile))
        # The four added fetches only sample this frame. Exposure and
        # invalid history must still be handled by the native branches.
        assert result.count('OpImageFetch ') == original.count('OpImageFetch ')+4
        assert all(result.count(op) == original.count(op) for op in checks)
        assert not re.search(r'OpExtInst %float %1 FMax %\d+ %float_0_180000007$', result, re.M)


def check(folder):
    data = (folder/'Payback 3.exe').read_bytes()
    version = BUILDS[sha256(data).hexdigest()]
    indirect = directional = 0
    modules = find_modules(data)
    if version == '1.4 Beta':
        assert len(modules) == 59
        assert {'CloudPanorama_comp.spv','TerrainNear_frag.spv','TonemapLens_frag.spv'} <= modules.keys()
    _, start, size = modules['native_taa.spv']
    check_taa(data[start:start+size], version)
    for name, (_, start, size) in modules.items():
        if not name.startswith(('IndirectPass_comp', 'Light_Directional')):
            continue
        blob = data[start:start+size]
        regular, plus = (disassemble(compile_module(name, blob, profile))
                         for profile in ('Realistic', 'Realistic+'))
        if name.startswith('Light_Directional'):
            directional += 1
            op = 'OpImageSampleImplicitLod '
            assert plus.count(op) == regular.count(op)+2
            continue
        indirect += 1
        for op in ('OpFunctionCall %v3float %traceScreenSpaceRay_Env_',
                   'OpFunctionCall %v3float %MakeSampleDir_', 'OpStore %indirectLight '):
            assert regular.count(op) == 2 and plus.count(op) == 3
        for result, counter, numerator in (('invNumSpec', 'numSpec', 'float_1'),
                                          ('shScale', 'numDiffuse', 'float_0_5')):
            assert re.search(rf'^(%\d+) = OpLoad %float %{counter}\n'
                             rf'(%\d+) = OpFDiv %float %{numerator} \1\n'
                             rf'OpStore %{result} \2$', plus, re.M)
        assert plus.count('OpImageWrite ') == regular.count('OpImageWrite ')
        assert plus.count('OpLoopMerge ') == regular.count('OpLoopMerge ')
        assert 'OpStore %numDiffuse %float_1' in plus
        assert re.search(r'OpExtInst %float %1 FClamp %\d+ %float_0 %float_6', plus)
    assert indirect == 4 and directional == 20
    print(f'OK: {version} — TAA for {len(PROFILES)} profiles, {indirect} indirect and {directional} directional lighting variants.')


if __name__ == '__main__':
    if not sys.argv[1:]:
        sys.exit('Provide one or more game directories.')
    for path in sys.argv[1:]:
        check(Path(path))
