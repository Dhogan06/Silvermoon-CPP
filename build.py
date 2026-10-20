#!/usr/bin/env python3
import argparse
import re
import shutil
import subprocess
import sys
from pathlib import Path

def run_command(cmd):
    """Safely executes terminal commands with clean status feedback."""
    print(f"\nRunning: {' '.join(cmd)}")
    try:
        subprocess.run(cmd, shell=False, check=True)
    except subprocess.CalledProcessError as e:
        print(f"\nError: Command failed with exit code {e.returncode}")
        sys.exit(e.returncode)

def get_project_version():
    """Extracts the version string identifier from project-config.cmake."""
    config_path = Path("cmake/project-config.cmake")
    if not config_path.exists():
        print(f"\nError: Configuration file missing at '{config_path}'")
        sys.exit(1)
    
    content = config_path.read_text()
    match = re.search(r'set\s*\(\s*SILVERMOON_VERSION_STRING\s*"([^"]+)"\s*\)', content)
    if not match:
        print("\nError: Could not extract SILVERMOON_VERSION_STRING from config file.")
        sys.exit(1)
    return match.group(1)

def execute_tests(cache_dir, out_dir, is_static):
    """Builds and launches the GoogleTest harness."""
    print("\n=== Running Silvermoon Test Harness ===")
    
    config_cmd = [
        "cmake", "-B", cache_dir, 
        "-DCMAKE_BUILD_TYPE=Debug", 
        "-DBUILD_TESTING=ON",
        f"-DSILVERMOON_CUSTOM_OUT={out_dir}"
    ]
    if is_static:
        config_cmd.append("-DSILVERMOON_STATIC=ON")
    run_command(config_cmd)
    
    run_command(["cmake", "--build", cache_dir, "--target", "run_tests"])
    
    print("\nExecuting CTest verification passes...")
    run_command(["ctest", "--test-dir", cache_dir, "--output-on-failure"])

def execute_pipeline(platform, mode, run_game, is_static, skip_tests, root_build_dir):
    """Orchestrates the CMake configuration and compilation stages."""
    version = get_project_version()
    suffix = "_static" if is_static else ""
    mode_str = f"{mode.lower()}{suffix}"
    
    # Define destination path configurations matching requirements
    cache_base = f"{root_build_dir}/cache/{platform}_{mode_str}"
    out_target = f"{root_build_dir}/out/{version}/{platform}/{mode_str}"

    # --- 1. Test Verification Logic ---
    if not skip_tests:
        if platform == "windows":
            test_cache = f"{root_build_dir}/cache/linux_test_verification{suffix}"
            test_out = f"{root_build_dir}/out/{version}/linux/debug_test_verification{suffix}"
            print("\nPlatform is Windows. Bootstrapping native environment to run test validations first...")
            execute_tests(test_cache, test_out, is_static)
            print("\nAll unit tests passed successfully. Continuing with compilation sequence...")
        else:
            execute_tests(cache_base, out_target, is_static)
            print("\nAll unit tests passed successfully. Continuing with compilation sequence...")

    print(f"\n=== Triggering Build Suite [{platform.upper()} | {mode.capitalize()}] ===")
    
    # 2. Configure compilation cache properties
    config_cmd = [
        "cmake", "-B", cache_base, 
        f"-DCMAKE_BUILD_TYPE={mode.capitalize()}", 
        "-DBUILD_TESTING=OFF",
        f"-DSILVERMOON_CUSTOM_OUT={out_target}"
    ]
    if is_static:
        config_cmd.append("-DSILVERMOON_STATIC=ON")
    if platform == "windows":
        config_cmd.append("-DCMAKE_TOOLCHAIN_FILE=cmake/mingw-toolchain.cmake")
        
    run_command(config_cmd)
    
    # 3. Compile the actual game target binary
    run_command(["cmake", "--build", cache_base, "--target", "Silvermoon"])
    
    # 4. Handle immediate post-build execution triggers
    if run_game:
        if platform == "windows":
            print("\nWarning: Skipping execution. Cannot natively run Windows binaries on Linux without Wine.")
        else:
            run_command(["cmake", "--build", cache_base, "--target", "run"])

def execute_debug(file):
    print("\n--- Running debugger---")
    run_command(["gdb", file])

def clean_workspace(remove_vendored, root_build_dir):
    """Scours the project workspace of generated build tracking structures."""
    print("\n--- Scrubbing Build Workspaces ---")
    
    build_path = Path(root_build_dir)
    if build_path.exists() and build_path.is_dir():
        print(f"Removing build folder directory: {build_path}/")
        shutil.rmtree(build_path)
    else:
        print(f"Target build directory '{build_path}/' is already clean.")
        
    if remove_vendored:
        vendored_path = Path("vendored")
        if vendored_path.exists() and vendored_path.is_dir():
            print(f"Removing download dependency tracking folder: {vendored_path}/")
            shutil.rmtree(vendored_path)
        else:
            print("Dependency cache folder 'vendored/' is already clean.")
            
    print("Workspace scrubbing operation completed.")

def main():
    parser = argparse.ArgumentParser(
        description="Silvermoon Core Orchestration & Automated Project Toolchain Engine",
        epilog="Examples:\n"
               "  ./build.py build -p linux -r\n"
               "  ./build.py build -p windows -m release --static --no-tests\n"
               "  ./build.py clean --all\n\n",
        formatter_class=argparse.RawTextHelpFormatter
    )
    
    subparsers = parser.add_subparsers(dest="command", required=True, title="Available Operations")
    
    build_parser = subparsers.add_parser("build", help="Configure, compile, test, and execute application targets")
    build_parser.add_argument("-p", "--platform", choices=["linux", "windows"], required=True, help="Target operating system")
    build_parser.add_argument("-m", "--mode", choices=["debug", "release"], default="debug", help="Compilation build profile template")
    build_parser.add_argument("-r", "--run", action="store_true", help="Boot application binary instantly post-build (Linux only)")
    build_parser.add_argument("--static", action="store_true", help="Force static compilation layout parameters")
    build_parser.add_argument("--no-tests", action="store_true", help="Completely bypass and suppress test suite validation loops")
    build_parser.add_argument("-o", "--output", default="build", help="Specify a custom root build output directory (Default: 'build')")

    test_parser = subparsers.add_parser("test", help="Configure, compile, and execute GoogleTest verification sweeps only")
    test_parser.add_argument("--static", action="store_true", help="Bind static library configuration requirements")
    test_parser.add_argument("-o", "--output", default="build", help="Specify a custom root build output directory (Default: 'build')")

    debug_parser = subparsers.add_parser("debug", help="Use gdb to debug program")
    debug_parser.add_argument("-f", "--file", default=f"build/out/{get_project_version()}/linux/debug/Silvermoon", help="Specify the binary to use for debugging (Default: 'build/out/{get_project_version()}/linux/debug')")

    clean_parser = subparsers.add_parser("clean", help="Erase generated compilation binaries and tracking directories")
    clean_parser.add_argument("--all", action="store_true", help="Wipe the third-party 'vendored/' cache folder alongside build paths")
    clean_parser.add_argument("-o", "--output", default="build", help="Specify the custom root build output directory to delete")

    args = parser.parse_args()

    if args.command == "clean":
        clean_workspace(args.all, args.output)
    elif args.command == "build":
        execute_pipeline(args.platform, args.mode, args.run, args.static, args.no_tests, args.output)
    elif args.command == "debug":
        execute_debug(args.file)
    elif args.command == "test":
        version = get_project_version()
        suffix = "_static" if args.static else ""
        cache_dir = f"{args.output}/cache/linux_debug{suffix}"
        out_dir = f"{args.output}/out/{version}/linux/debug{suffix}"
        execute_tests(cache_dir, out_dir, args.static)

if __name__ == "__main__":
    main()
