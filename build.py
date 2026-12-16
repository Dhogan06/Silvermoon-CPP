#!/usr/bin/env python3
"""Silvermoon build tool: configure, build, test, run, debug, clean."""
import argparse
import os
import re
import shutil
import subprocess
import sys
from dataclasses import dataclass
from pathlib import Path

BUILD_TYPES = {"debug": "Debug", "release": "Release", "relwithdebinfo": "RelWithDebInfo"}
PLATFORMS = ("linux", "windows")
TOOLCHAINS = {"windows": "mingw-toolchain.cmake"}


def run(cmd, cwd=None):
    cmd = [str(c) for c in cmd]
    print(f"\n$ {' '.join(cmd)}")
    try:
        subprocess.run(cmd, check=True, cwd=cwd)
    except FileNotFoundError:
        sys.exit(f"Error: '{cmd[0]}' was not found on PATH.")
    except subprocess.CalledProcessError as e:
        sys.exit(e.returncode)


def project_version():
    config = Path("game/cmake/config.cmake")
    if not config.exists():
        sys.exit(f"Error: '{config}' is missing. Run build.py from the workspace root.")
    m = re.search(r'set\s*\(\s*SILVERMOON_VERSION_STRING\s*"([^"]+)"', config.read_text())
    if not m:
        sys.exit("Error: SILVERMOON_VERSION_STRING not found in config.cmake.")
    return m.group(1)


@dataclass(frozen=True)
class Profile:
    platform: str
    mode: str
    root: str

    @property
    def cache(self):
        return Path(self.root) / "cache" / f"{self.platform}_{self.mode}"

    @property
    def out(self):
        return Path(self.root) / "out" / project_version() / self.platform / self.mode

    @property
    def binary(self):
        name = "Silvermoon.exe" if self.platform == "windows" else "Silvermoon"
        return self.out / name


def configure(p, tests, a):
    cmd = [
        "cmake", "-B", p.cache,
        f"-DCMAKE_BUILD_TYPE={BUILD_TYPES[p.mode]}",
        f"-DBUILD_TESTING={'ON' if tests else 'OFF'}",
        f"-DSILVERMOON_TEST_ENGINE={'ON' if a.engine_tests else 'OFF'}",
        # profiles.cmake expects this relative to the workspace root.
        f"-DSILVERMOON_CUSTOM_OUT={os.path.relpath(p.out)}",
    ]
    if a.generator:
        cmd += ["-G", a.generator]
    if p.platform in TOOLCHAINS:
        # Absolute, so it doesn't depend on how CMake resolves relative paths.
        toolchain = Path(TOOLCHAINS[p.platform]).resolve()
        cmd.append(f"-DCMAKE_TOOLCHAIN_FILE={toolchain}")
    cmd += [f"-D{d}" for d in a.defines]
    run(cmd)


def build(p, targets, jobs):
    cmd = ["cmake", "--build", p.cache]
    if jobs:
        cmd += ["-j", jobs]
    if targets:
        cmd += ["--target", *targets]
    run(cmd)


def ctest(p, a):
    cmd = ["ctest", "--test-dir", p.cache, "--output-on-failure"]
    if a.jobs:
        cmd += ["-j", a.jobs]
    if getattr(a, "filter", None):
        cmd += ["-R", a.filter]
    run(cmd)


def run_tests(p, a):
    """Native (Linux) configure + build of every test executable + ctest."""
    configure(p, True, a)
    build(p, ["all_tests"], a.jobs)
    ctest(p, a)


def run_binary(binary, args, windows=False):
    binary = Path(binary).resolve()
    if not binary.is_file():
        sys.exit(f"Error: no binary at '{binary}'. Build it first.")
    cmd = [binary, *args]
    if windows:
        wine = shutil.which("wine64") or shutil.which("wine")
        if not wine:
            print("\nWarning: install Wine to run Windows binaries on Linux.")
            return
        cmd = [wine, *cmd]
    # cwd is the binary's folder so relative asset paths resolve.
    run(cmd, cwd=binary.parent)


def cmd_build(a):
    p = Profile(a.platform, a.mode, a.output)
    targets = list(a.target or ["Silvermoon"])

    if a.tests and p.platform != "linux":
        print("\nCross build: running the tests natively on Linux first.")
        run_tests(Profile("linux", "debug", a.output), a)

    native_tests = a.tests and p.platform == "linux"
    configure(p, native_tests, a)
    build(p, targets + (["all_tests"] if native_tests else []), a.jobs)
    if native_tests:
        ctest(p, a)

    if a.run:
        run_binary(p.binary, [], windows=(p.platform == "windows"))


def cmd_test(a):
    run_tests(Profile("linux", a.mode, a.output), a)


def cmd_run(a):
    p = Profile(a.platform, a.mode, a.output)
    run_binary(a.file or p.binary, a.args, windows=(p.platform == "windows"))


def cmd_debug(a):
    binary = a.file or Profile("linux", a.mode, a.output).binary
    run(["gdb", binary])


def cmd_clean(a):
    for path in [Path(a.output)] + ([Path("vendored")] if a.all else []):
        if path.is_dir():
            print(f"Removing {path}/")
            shutil.rmtree(path)
        else:
            print(f"{path}/ is already clean.")


def main():
    common = argparse.ArgumentParser(add_help=False)
    common.add_argument("-m", "--mode", choices=list(BUILD_TYPES), default="debug")
    common.add_argument("-o", "--output", default="build", help="build root (default: build)")
    common.add_argument("-j", "--jobs", type=int, default=os.cpu_count())
    common.add_argument("-G", "--generator", help="CMake generator, e.g. Ninja")
    common.add_argument("-D", dest="defines", action="append", default=[],
                        metavar="VAR=VALUE", help="extra CMake cache entry (repeatable)")
    common.add_argument("--engine-tests", action=argparse.BooleanOptionalAction, default=True,
                        help="include the engine's tests")

    parser = argparse.ArgumentParser(description="Silvermoon build tool")
    sub = parser.add_subparsers(dest="command", required=True)

    b = sub.add_parser("build", parents=[common], help="configure, build, test")
    b.add_argument("-p", "--platform", choices=PLATFORMS, default="linux")
    b.add_argument("-t", "--target", action="append",
                   help="target to build instead of Silvermoon (repeatable)")
    b.add_argument("--tests", action=argparse.BooleanOptionalAction, default=True)
    b.add_argument("-r", "--run", action="store_true",
                   help="run after building (Windows binaries need Wine)")
    b.set_defaults(fn=cmd_build)

    t = sub.add_parser("test", parents=[common], help="build and run tests only")
    t.add_argument("-R", "--filter", help="ctest regex, e.g. 'Player'")
    t.set_defaults(fn=cmd_test)

    r = sub.add_parser("run", parents=[common], help="run a built binary")
    r.add_argument("-p", "--platform", choices=PLATFORMS, default="linux")
    r.add_argument("-f", "--file")
    r.add_argument("args", nargs=argparse.REMAINDER)
    r.set_defaults(fn=cmd_run)

    d = sub.add_parser("debug", parents=[common], help="open the binary in gdb")
    d.add_argument("-f", "--file")
    d.set_defaults(fn=cmd_debug)

    c = sub.add_parser("clean", help="delete the build root")
    c.add_argument("-o", "--output", default="build")
    c.add_argument("--all", action="store_true", help="also delete vendored/")
    c.set_defaults(fn=cmd_clean)

    args = parser.parse_args()
    args.fn(args)


if __name__ == "__main__":
    main()