"""Check the generated lighting shaders using a supported local executable."""
from hashlib import sha256
from pathlib import Path
import re
import subprocess
import sys

from .generate import compile_module, find_modules
from Menu.build import BUILDS


def disassemble(code):
    return subprocess.check_output(['spirv-dis', '--no-indent', '-'], input=code).decode()


def check(folder):
    data = (folder/'Payback 3.exe').read_bytes()
    version = BUILDS[sha256(data).hexdigest()]
    indirect = directional = 0
    for name, (_, start, size) in find_modules(data).items():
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
    print(f'OK: {version} — {indirect} indirect and {directional} directional lighting variants.')


if __name__ == '__main__':
    if not sys.argv[1:]:
        sys.exit('Provide one or more game directories.')
    for path in sys.argv[1:]:
        check(Path(path))
