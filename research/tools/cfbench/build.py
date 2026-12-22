"""Build unmodified releases and local-only simulated clocks, with exact input hashes."""

import hashlib
import json
import os
import platform
import re
import shutil
import subprocess
from dataclasses import dataclass
from pathlib import Path

from . import HERE, OUT, RESEARCH, ROOT, SCORER, SCORER_HASH, sha, write_json

ALIASES = {
    "v20cf": RESEARCH / "sources/former_names/solver_v20_submit.cpp",
    "v17q": RESEARCH / "experiments/research_time/solver_v17_quarter_submit.cpp",
    "v17d": RESEARCH / "experiments/research_family/solver_v17_densegate_submit.cpp",
}
ARCHES = ("native", "x64", "gnu", "project")


def capture(cmd):
    return subprocess.check_output(cmd, text=True, stderr=subprocess.STDOUT).strip()


@dataclass
class Toolchain:
    engine: str
    standard: str

    def __post_init__(self):
        if self.engine not in ARCHES or self.standard not in ("20", "23"):
            raise ValueError("unknown engine or C++ standard")
        major = "13" if self.standard == "20" else "14"
        candidates = (
            ["g++-" + major, "g++"]
            if self.engine == "gnu"
            else ["clang++", "g++"]
            if self.engine == "x64"
            else ["g++", "clang++"]
        )
        cxx = os.getenv("CF_CXX" + self.standard)
        self.bin = cxx or next((shutil.which(p) for p in candidates if shutil.which(p)), None)
        if not self.bin:
            raise ValueError(f"no compiler available for {self.engine} C++{self.standard}")
        self.version = capture([self.bin, "--version"]).splitlines()[0]
        self.triple = capture([self.bin, "-dumpmachine"])
        self.arch = self.triple.split("-")[0]
        self.gnu = "clang" not in self.version.lower() and "gcc" in capture([self.bin, "-v"]).lower()
        if self.engine == "gnu":
            if not self.gnu:
                raise ValueError(
                    "This g++ is Clang. Select native or x64, or set CF_CXX"
                    + self.standard
                    + " to a GNU C++ compiler."
                )
            self.gnu_version = capture([self.bin, "-dumpfullversion"])
        self.target_flags = []
        if self.engine == "x64" and self.arch != "x86_64":
            if platform.system() != "Darwin" or self.gnu:
                raise ValueError("x64 requires an x86_64 host or macOS Clang with Rosetta")
            self.target_flags += ["-arch", "x86_64"]
            self.arch = "x86_64"
        self.flags = ["-Wall", "-std=c++" + self.standard]
        if self.engine == "project":
            self.flags += ["-O3", "-march=native"]
        else:
            self.flags += ["-O2", "-DONLINE_JUDGE"]
            if self.gnu and platform.system() == "Linux":
                self.flags += ["-static"]
        self.tag = f"{self.engine}-{self.arch}-cxx{self.standard}"
        self.directory = OUT / "build" / self.tag
        self.directory.mkdir(parents=True, exist_ok=True)

    def metadata(self):
        return dict(
            engine=self.engine,
            compiler=self.version,
            driver=self.bin,
            triple=self.triple,
            arch=self.arch,
            standard=self.standard,
            os=platform.system(),
            flags=self.target_flags + self.flags,
        )

    def compile(self, path, name, text=None, flags=None):
        path = Path(path).resolve()
        flags = self.target_flags + (self.flags if flags is None else flags)
        meta = {**self.metadata(), "source": str(path), "source_sha": sha(path), "flags": flags}
        if text is not None:
            meta["generated_sha"] = hashlib.sha256(text.encode()).hexdigest()
        key = hashlib.sha256(json.dumps(meta, sort_keys=True).encode()).hexdigest()[:16]
        binary = self.directory / (name + "-" + key)
        proof = (
            binary.with_suffix(".build.json")
            if "." not in binary.name
            else Path(str(binary) + ".build.json")
        )
        if binary.exists() and proof.is_file() and os.access(binary, os.X_OK):
            if json.loads(proof.read_text())["binary_sha"] == sha(binary):
                return binary
        source = path
        if text is not None:
            source = Path(str(binary) + ".cpp")
            source.write_text(text)
        command = [self.bin, *flags, str(source), "-o", str(binary)]
        p = subprocess.run(command, text=True, capture_output=True)
        Path(str(binary) + ".log").write_text(p.stdout + p.stderr)
        if p.returncode:
            raise RuntimeError("Build failed for " + name + "\n" + p.stderr[-1700:])
        write_json(proof, {**meta, "binary_sha": sha(binary), "command": command})
        return binary

    def scorer(self):
        if sha(SCORER) != SCORER_HASH:
            raise ValueError("The official scorer source has changed. Check it before measuring.")
        flags = ["-O2", "-std=c++17"]
        if self.engine == "gnu" and platform.system() == "Linux":
            flags.append("-static")
        return self.compile(SCORER, "score", flags=flags)


def source(version):
    p = ALIASES.get(version)
    if not p:
        p = Path(version) if version.endswith(".cpp") else ROOT / "versions/compact" / (version + ".cpp")
    if not p.is_file():
        raise ValueError("Cannot find C++ source " + str(p))
    return p.resolve()


wall_re = r"double\s+wall\s*=\s*chrono::duration<double>\(chrono::steady_clock::now\(\)\s*-\s*T_START\)\.count\(\)\s*;"
old_re = r"double\s+cpu\s*=\s*double\(clock\(\)\s*-\s*CPU_START\)\s*/\s*CLOCKS_PER_SEC\s*;"
cpu_re = r"double\s+c\s*=\s*processCPU\(\)\s*;"


def clock_variant(raw):
    """Replace the two clock readings only, preserving all limits and decision code."""
    if "CPU_START" not in raw or "ROUTE_TL" not in raw:
        raise ValueError("Simulation needs the project timer. Use release for other binaries.")
    has_win = "MOCK_WIN" in raw
    s, n = re.subn(wall_re, "double wall=cf_meter::meter.wall(CPU_START);", raw)
    s, c = re.subn(cpu_re, "double c=cf_meter::meter.observed();", s)
    s, legacy = re.subn(old_re, "double cpu=wall;", s)
    if (n, c, legacy) != (2 if has_win else 1, int(has_win), 1):
        raise ValueError(f"Unrecognized timer {(n, c, legacy)}. No simulated build was produced.")
    return (HERE / "sim_clock.hpp").read_text() + "\n" + s


def build_arm(tc, version, mode):
    path = source(version)
    data = path.read_bytes()
    raw = data.decode("utf8")
    name = path.stem if version.endswith(".cpp") else version
    if not re.fullmatch("[a-zA-Z0-9_+-]+", name):
        raise ValueError("Use a short alphanumeric C++ filename")
    flags = tc.flags.copy()
    mock = "MOCK_WIN" in raw and tc.engine != "project"
    if mode == "sim" and "MOCK_WIN" in raw:
        mock = True
    if mock:
        flags.append("-DMOCK_WIN")
    script = clock_variant(raw) if mode == "sim" else None
    binary = tc.compile(path, name + "-" + mode, script, flags)
    size = len(data)
    newlines = data.count(b"\n")
    crlf = size + newlines - data.count(b"\r\n")
    match = re.search(r'ROUTE_TL"\s*,\s*"([0-9.]+)"', raw)
    guard = re.findall(r"wall\s*\*\s*\(\s*([0-9.]+)\s*/\s*([0-9.]+)\s*\)", raw)
    ratio = guard[0 if mock else -1] if guard else (None, None)
    return dict(
        name=name,
        path=str(binary),
        sha256=sha(binary),
        source=str(path),
        source_sha=sha(path),
        size=size,
        lines=newlines,
        crlf=crlf,
        fits=crlf <= 65536,
        default=match[1] if match else None,
        branch="processCPU" if mock else "clock",
        wall_ratio=ratio,
        flags=tc.target_flags + flags,
        mode=mode,
        modified=script is not None,
    )
