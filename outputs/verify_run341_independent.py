#!/usr/bin/env python3
"""Independently verify PR #64 CI run 341 and its RC88 package."""
from __future__ import annotations

import hashlib
import io
import json
import re
import struct
import subprocess
import zipfile
from pathlib import Path, PurePosixPath

root = Path(__file__).resolve().parents[1]
out = root / "outputs"
head = "2ad726d964e4c4b400c0b863c12cbc10ecd1eca2"
parent = "48daf47269e74822bee69b7b05b7cdb25ee25efd"
run_id = 47046164107
artifact_id = 15690648419
expected_outer_size = 3374967
expected_outer_sha = "bfd3b4e0b588653e2d89670ff89ea6268a6a3ed24297ba90887b50015f94498c"
artifact_path = out / "Soggfy-Windows-x64-run341-artifact.zip"
sha = lambda data: hashlib.sha256(data).hexdigest()

outer_bytes = artifact_path.read_bytes()
assert len(outer_bytes) == expected_outer_size
assert sha(outer_bytes) == expected_outer_sha
assert subprocess.run(["git", "cat-file", "-e", head + "^{commit}"], cwd=root).returncode == 0
assert subprocess.run(["git", "show", "-s", "--format=%P", head], cwd=root, check=True,
                      capture_output=True, text=True).stdout.strip() == parent
assert subprocess.run(["git", "rev-parse", "HEAD"], cwd=root, check=True,
                      capture_output=True, text=True).stdout.strip() == head

with zipfile.ZipFile(io.BytesIO(outer_bytes)) as outer:
    assert outer.testzip() is None
    assert outer.namelist() == ["Soggfy-v3.0.0-rc.88-Windows-x64.zip"]
    inner_bytes = outer.read(outer.namelist()[0])

def parse_pe(data: bytes):
    assert data[:2] == b"MZ"
    pe = struct.unpack_from("<I", data, 0x3C)[0]
    assert data[pe:pe + 4] == b"PE\0\0"
    machine, count, _, _, _, opt_size, _ = struct.unpack_from("<HHIIIHH", data, pe + 4)
    opt = pe + 24
    magic = struct.unpack_from("<H", data, opt)[0]
    assert machine == 0x8664 and magic == 0x20B
    import_rva, _ = struct.unpack_from("<II", data, opt + 112 + 8)
    section_base = opt + opt_size
    sections = []
    for index in range(count):
        off = section_base + 40 * index
        vsize, va, raw_size, raw = struct.unpack_from("<IIII", data, off + 8)
        section_name = data[off:off + 8].split(b"\0", 1)[0].decode("ascii", "replace")
        sections.append((section_name, va, max(vsize, raw_size), raw, raw_size))

    def offset(rva):
        for _, va, span, raw, raw_size in sections:
            if va <= rva < va + span:
                pos = raw + rva - va
                assert pos < len(data) and rva - va < raw_size
                return pos
        raise AssertionError(f"unmapped PE RVA {rva:x}")

    imports = []
    if import_rva:
        pos = offset(import_rva)
        for _ in range(512):
            oft, stamp, forwarder, name_rva, first = struct.unpack_from("<IIIII", data, pos)
            if not any((oft, stamp, forwarder, name_rva, first)):
                break
            begin = offset(name_rva)
            end = data.index(b"\0", begin)
            imports.append(data[begin:end].decode("ascii").lower())
            pos += 20
        else:
            raise AssertionError("unterminated PE import table")
    forbidden = {"libwinpthread-1.dll", "libgcc_s_seh-1.dll", "libstdc++-6.dll", "ucrtbase.dll"}
    assert {"kernel32.dll", "msvcrt.dll"} <= set(imports)
    assert not forbidden.intersection(imports)
    return {"machine": f"0x{machine:04x}", "optional_magic": f"0x{magic:04x}",
            "sections": [s[0] for s in sections], "imports": imports}

with zipfile.ZipFile(io.BytesIO(inner_bytes)) as package:
    assert package.testzip() is None
    names = package.namelist()
    assert len(names) == 35 and len(set(names)) == 35
    for name in names:
        path = PurePosixPath(name)
        info = package.getinfo(name)
        assert name and not path.is_absolute() and ".." not in path.parts
        assert "\\" not in name and not re.match(r"^[A-Za-z]:", name)
        assert (info.external_attr >> 16) & 0o170000 != 0o120000
    contents = {name: package.read(name) for name in names}

manifest = {}
for line in contents["SHA256SUMS.txt"].decode("ascii").splitlines():
    match = re.fullmatch(r"([0-9a-f]{64})  (.+)", line)
    assert match, f"malformed manifest row: {line!r}"
    digest, name = match.groups()
    assert name not in manifest and name in contents and sha(contents[name]) == digest, name
    manifest[name] = digest
assert len(manifest) == 7

helper_digest = contents["VALIDATION_WORKER.txt"].decode("ascii").strip()
assert re.fullmatch(r"[0-9a-f]{64}", helper_digest)
helper_name = f"SoggfyValidation-{helper_digest}.exe"
assert helper_name in contents and f"Launcher/{helper_name}" in contents
assert contents[helper_name] == contents[f"Launcher/{helper_name}"]
assert sha(contents[helper_name]) == helper_digest
assert helper_digest.encode("ascii") in contents["version.dll"]
assert contents["version.dll"] == contents["Launcher/Soggfy.dll"]

required = {
    "version.dll", "Launcher/Soggfy.exe", "Launcher/Soggfy.dll", "SpotifyHistory.ini",
    "Launcher/SpotifyHistory.ini", "BUILDINFO.txt", "SHA256SUMS.txt", "README.md",
    "Scripts/Install.ps1", "Scripts/Uninstall.ps1", "Scripts/PostProcess.ps1",
    "Scripts/ConverterProcess.cs", "Scripts/Diagnose.ps1", "Scripts/ValidationWorker.ps1",
    "VALIDATION_WORKER.txt", "third-party/libvorbis/LICENSE.txt", "third-party/libFLAC/LICENSE.txt",
}
assert required <= set(names)

source_map = {
    "VERSION": "VERSION", "README.md": "README.md", "CHANGELOG.md": "CHANGELOG.md",
    "RELEASE_NOTES.md": "RELEASE_NOTES.md", "UPSTREAMS.md": "UPSTREAMS.md",
    "MILESTONES.md": "MILESTONES.md", "NATIVE_IDENTITY_AUDIT.md": "NATIVE_IDENTITY_AUDIT.md",
    "METADATA_REFRESH_DESIGN.md": "METADATA_REFRESH_DESIGN.md", "LICENSE": "LICENSE",
    "SpotifyHistory.ini": "SpotifyHistory.ini", "Scripts/Install.ps1": "Scripts/Install.ps1",
    "Scripts/ValidationWorker.ps1": "Scripts/ValidationWorker.ps1",
    "Scripts/Uninstall.ps1": "Scripts/Uninstall.ps1", "Scripts/PostProcess.ps1": "Scripts/PostProcess.ps1",
    "Scripts/ConverterProcess.cs": "Scripts/ConverterProcess.cs", "Scripts/Diagnose.ps1": "Scripts/Diagnose.ps1",
    "Launcher/SpotifyHistory.ini": "SpotifyHistory.ini",
    "third-party/minhook/LICENSE.txt": "native/vendor/minhook/LICENSE.txt",
    "third-party/libogg/LICENSE.txt": "native/vendor/libogg/LICENSE.txt",
    "third-party/cef/LICENSE.txt": "native/vendor/cef/LICENSE.txt",
    "third-party/soggfy/LICENSE.txt": "native/vendor/soggfy/LICENSE.txt",
    "third-party/libvorbis/LICENSE.txt": "native/vendor/libvorbis/COPYING",
    "third-party/libFLAC/LICENSE.txt": "native/vendor/libFLAC/COPYING.Xiph",
    "third-party/libpng/LICENSE.txt": "native/vendor/libpng/LICENSE",
    "third-party/zlib/LICENSE.txt": "native/vendor/zlib/LICENSE",
    "third-party/libjpeg-turbo/LICENSE.txt": "native/vendor/libjpeg-turbo/LICENSE.md",
    "third-party/libjpeg-turbo/README.ijg": "native/vendor/libjpeg-turbo/README.ijg",
}
for archived, source in source_map.items():
    packaged = contents[archived].replace(b"\r\n", b"\n")
    committed = subprocess.run(["git", "show", f"{head}:{source}"], cwd=root, check=True,
                               stdout=subprocess.PIPE).stdout.replace(b"\r\n", b"\n")
    assert packaged == committed, archived

embedded_ui = contents["version.dll"]
fragments = [
    "function isCollectionHeaderButton(",
    "More options for ",
    "function collectionFromRoute()",
    "const collectionUri=[selection?.contextUri,...(selection?.trackUris||[])]",
    "const collectionUri=contextUris.find(uri=>/^spotify:(playlist|album):[A-Za-z0-9]+$/",
    "if(sgf.hasM3UContext?.(collectionUri))",
    "sgf.generateM3U?.(collectionUri)",
]
for fragment in fragments:
    assert fragment.encode("utf-16le") in embedded_ui, fragment

pe_checks = {
    name: parse_pe(contents[name])
    for name in ["version.dll", "Launcher/Soggfy.exe", helper_name]
}
assert any(section.startswith(".rsrc") for section in pe_checks["version.dll"]["sections"])

changed_files = subprocess.run(["git", "diff", "--name-only", parent, head], cwd=root,
                               check=True, capture_output=True, text=True).stdout.splitlines()
assert changed_files == ["MILESTONES.md", "README.md", "outputs/Soggfy-run340-package-evidence.json", "outputs/verify_run340_independent.py"]

prior_path = out / "Soggfy-run340-artifact.zip"
prior_bytes = prior_path.read_bytes()
prior_sha = "15dae88b6edacc5c51435d317e14e1e0bfb7729d46dddf2360bcfe4b8ee0b757"
assert sha(prior_bytes) == prior_sha
with zipfile.ZipFile(io.BytesIO(prior_bytes)) as prior_outer:
    assert prior_outer.testzip() is None
    prior_package_bytes = prior_outer.read("Soggfy-v3.0.0-rc.88-Windows-x64.zip")
with zipfile.ZipFile(io.BytesIO(prior_package_bytes)) as prior_package:
    assert prior_package.testzip() is None
    prior_files = {n: prior_package.read(n) for n in prior_package.namelist()}
def normalized_name(name: str) -> str:
    return re.sub(r"(^|/)SoggfyValidation-[0-9a-f]{64}\.exe$",
                  r"\1SoggfyValidation-<digest>.exe", name)

prior_normalized = {normalized_name(n): data for n, data in prior_files.items()}
current_normalized = {normalized_name(n): data for n, data in contents.items()}
assert set(prior_normalized) == set(current_normalized)
changed_package_members = sorted(n for n in current_normalized
                                 if current_normalized[n] != prior_normalized[n])


package_path = out / "Soggfy-v3.0.0-rc.88-Windows-x64-run341.zip"
if package_path.exists():
    assert package_path.read_bytes() == inner_bytes
else:
    package_path.write_bytes(inner_bytes)

report = {
    "run": 341, "run_id": run_id, "artifact_id": artifact_id,
    "head": head, "parent": parent, "result": "PASS",
    "outer_artifact": {"bytes": len(outer_bytes), "sha256": sha(outer_bytes)},
    "package": {"name": "Soggfy-v3.0.0-rc.88-Windows-x64.zip",
                "bytes": len(inner_bytes), "sha256": sha(inner_bytes), "members": len(contents)},
    "checks": {
        "zip_crc_and_safe_unique_members": True,
        "manifest_hashes": len(manifest),
        "validation_worker_binding": True,
        "amd64_pe32_plus_and_imports": pe_checks,
        "packaged_source_text_files_matched_exact_head": len(source_map),
        "embedded_classic_header_m3u_fix": fragments,
        "exact_head_parent_and_change_scope": changed_files,
        "changed_members_from_run340": changed_package_members,
        "build_info_baseline": prior_files["BUILDINFO.txt"].decode("utf-8"),
        "build_info_current": contents["BUILDINFO.txt"].decode("utf-8"),
    },
    "limitations": ["Package provenance does not establish live Spotify acceptance."],
}
report_path = out / "Soggfy-run341-package-evidence.json"
report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
print(json.dumps(report, indent=2))
