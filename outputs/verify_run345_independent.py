#!/usr/bin/env python3
"""Independently verify PR #64 CI run 345 and its RC88 package."""
from __future__ import annotations

from pathlib import Path

root = Path(__file__).resolve().parents[1]
template = root / "outputs" / "verify_run343_independent.py"
source = template.read_text(encoding="utf-8")
replacements = {
    '"""Independently verify PR #64 CI run 343 and its RC88 package."""':
        '"""Independently verify PR #64 CI run 345 and its RC88 package."""',
    'head = "9a082f9e5dcbcab1482b3bcb1269161df1d450c2"':
        'head = "155f0be2eee4cad944bbb7a20c4e310b77e6e718"',
    'parent = "634622645818802acedbd855ebcd66a2152e93ee"':
        'parent = "bf38b0eb68c89d6060722ae5ebe9ac489c188f00"',
    'run_id = 47052169373': 'run_id = 47059847977',
    'artifact_id = 15694022111': 'artifact_id = 15698570297',
    'expected_outer_size = 3375368': 'expected_outer_size = 3376184',
    'expected_outer_sha = "026eb16e36b25b778290b18c7ad339c8b161a9d30d95f4858efcd0cf0fd40a64"':
        'expected_outer_sha = "5b8ce0f01f2f7ac90907a6f5942dc5463f38693007c831f06af67d0417679a3d"',
    'artifact_path = out / "Soggfy-Windows-x64-run343-artifact.zip"':
        'artifact_path = out / "Soggfy-Windows-x64-run345-artifact.zip"',
    'assert changed_files == ["outputs/Soggfy-run341-package-evidence.json", "outputs/verify_run341_independent.py"]':
        'assert changed_files == ["MILESTONES.md", "README.md", "outputs/Soggfy-run344-package-evidence.json", "outputs/verify_run344_independent.py"]',
    'prior_path = out / "Soggfy-Windows-x64-run341-artifact.zip"':
        'prior_path = out / "Soggfy-Windows-x64-run344-artifact.zip"',
    'prior_sha = "bfd3b4e0b588653e2d89670ff89ea6268a6a3ed24297ba90887b50015f94498c"':
        'prior_sha = "b1387e8399e25ad6a6ee95b997c88d7beed9a1318df7404744c47f206060627d"',
    '"changed_members_from_run341": changed_package_members':
        '"changed_members_from_run344": changed_package_members',
    'package_path = out / "Soggfy-v3.0.0-rc.88-Windows-x64-run343.zip"':
        'package_path = out / "Soggfy-v3.0.0-rc.88-Windows-x64-run345.zip"',
    '"run": 343, "run_id": run_id, "artifact_id": artifact_id':
        '"run": 345, "run_id": run_id, "artifact_id": artifact_id',
    'report_path = out / "Soggfy-run343-package-evidence.json"':
        'report_path = out / "Soggfy-run345-package-evidence.json"',
}
for old, new in replacements.items():
    assert source.count(old) == 1, f"expected one template occurrence: {old}"
    source = source.replace(old, new)
exec(compile(source, str(template), "exec"), {"__file__": str(__file__), "__name__": "__main__"})
