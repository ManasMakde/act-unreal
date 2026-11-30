#!/usr/bin/env python3

import argparse
import platform
import re
import subprocess
import sys
import time
from pathlib import Path


# Names and defaults
ENGINE_PATH = str(Path.home() / "Unreal Engine" / "Source")  # folder that contains the Engine folder
PROJECT_FILE_NAME = "ActDemo.uproject"
EDITOR_TARGET = "ActDemoEditor"
DEFAULT_FILTER = "ActDemo"
BUILD_CONFIG = "Development"
SUCCESS_RESULT = "Success"
ERROR_MARKER = "Error:"
RESULT_REGEX = re.compile(r"Test Completed\. Result=\{(.+?)\} Name=\{.+?\} Path=\{(.+?)\}")
EDITOR_FLAGS = ["-unattended", "-nopause", "-nullrhi", "-NoSound", "-stdout", "-FullStdOutLogOutput"]
COMPLETE_REGEX = re.compile(r"TEST COMPLETE\. EXIT CODE: (-?\d+)")
SHUTDOWN_GRACE_SECONDS = 15
BEGIN_EVENTS_MARKER = "BeginEvents:"
END_EVENTS_MARKER = "EndEvents:"
LOCATION_REGEX = re.compile(r"\s*\[[^\]]*\(\d+\)\]$")
START_REGEX = re.compile(r"Test Started\. Name=\{.+?\} Path=\{(.+?)\}")
CRASH_MARKERS = ["Critical error:", "appError called", "Fatal error:"]
CRASH_RESULT = "Crashed"


# Exit codes
EXIT_OK = 0
EXIT_FAILED = 1
EXIT_BAD_SETUP = 2

# Per OS engine paths
PLATFORMS = {
    "Linux": {
        "ue_platform": "Linux",
        "build": "Engine/Build/BatchFiles/Linux/Build.sh",
        "editor": "Engine/Binaries/Linux/UnrealEditor-Cmd",
    },
    "Windows": {
        "ue_platform": "Win64",
        "build": "Engine/Build/BatchFiles/Build.bat",
        "editor": "Engine/Binaries/Win64/UnrealEditor-Cmd.exe",
    },
    "Darwin": {
        "ue_platform": "Mac",
        "build": "Engine/Build/BatchFiles/Mac/Build.sh",
        "editor": "Engine/Binaries/Mac/UnrealEditor-Cmd",
    },
}


def parse_args():
    parser = argparse.ArgumentParser(description="Build and run all Act automation tests")
    parser.add_argument("--engine", default=ENGINE_PATH, help="engine root folder, defaults to ENGINE_PATH")
    parser.add_argument("--project", default=str(Path(__file__).resolve().parent / PROJECT_FILE_NAME), help="path to the uproject file")
    parser.add_argument("--filter", default=DEFAULT_FILTER, help="test name prefix to run")
    parser.add_argument("--skip-build", action="store_true", help="skip building the editor target")
    parser.add_argument("--quiet", action="store_true", help="print only test results and the summary")
    return parser.parse_args()
def build_editor(build_script, ue_platform, project_path):
    command = [str(build_script), EDITOR_TARGET, ue_platform, BUILD_CONFIG, "-project=" + str(project_path), "-waitmutex"]
    print("Building " + EDITOR_TARGET + "...", flush=True)
    return subprocess.call(command) == 0
def record_result(results, name, result, verbose):
    errors = []
    results.append((name, result, errors))

    if not verbose:
        tag = "PASS" if result == SUCCESS_RESULT else "FAIL"
        print("[" + tag + "] " + name, flush=True)

    return errors
def shut_down_process(process, force_kill=False):
    if force_kill:
        process.kill()

    process.stdout.close()

    try:
        process.wait(timeout=SHUTDOWN_GRACE_SECONDS)
    except subprocess.TimeoutExpired:
        print("WARNING: editor did not exit after tests completed, killing it", flush=True)
        process.kill()
        process.wait()
def run_tests(editor_path, project_path, test_filter, verbose):
    exec_cmds = "-ExecCmds=Automation RunTests " + test_filter + "; Quit"
    command = [str(editor_path), str(project_path), exec_cmds] + EDITOR_FLAGS

    results = []
    current_errors = []
    current_test = ""
    is_collecting = False
    is_crashed = False
    process = subprocess.Popen(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace")

    for line in process.stdout:
        line = line.rstrip()
        if verbose:
            print(line, flush=True)

        start_match = START_REGEX.search(line)
        match = RESULT_REGEX.search(line)
        if start_match:
            current_test = start_match.group(1)
        elif match:
            current_errors = record_result(results, match.group(2), match.group(1), verbose)
        elif BEGIN_EVENTS_MARKER in line:
            is_collecting = True
        elif END_EVENTS_MARKER in line:
            is_collecting = False
        elif is_collecting and ERROR_MARKER in line:
            message = line.split(ERROR_MARKER, 1)[1].strip()
            current_errors.append(LOCATION_REGEX.sub("", message))

        # Stop reading if the editor crashed
        if any(marker in line for marker in CRASH_MARKERS):
            is_crashed = True
            print("WARNING: editor crashed during " + current_test, flush=True)
            crash_errors = record_result(results, current_test, CRASH_RESULT, verbose)
            crash_errors.append(line.strip())
            break

        # Stop reading once the editor reports completion
        if COMPLETE_REGEX.search(line):
            break

    shut_down_process(process, is_crashed)
    return results
def print_summary(results, elapsed_seconds):
    failed = [r for r in results if r[1] != SUCCESS_RESULT]
    passed_count = len(results) - len(failed)

    print("")
    print("========== Test Summary ==========")
    print("Total:  " + str(len(results)))
    print("Passed: " + str(passed_count))
    print("Failed: " + str(len(failed)))
    print("Time:   " + format(elapsed_seconds, ".1f") + "s")

    for name, result, errors in failed:
        print("")
        print("FAILED " + name + " (result=" + result + ")")
        for error in errors:
            print("    " + error)

    print("==================================", flush=True)
    return len(failed)
def main():
    args = parse_args()

    # Check setup
    if not args.engine:
        print("WARNING: engine path is empty, set ENGINE_PATH at the top of the script")
        return EXIT_BAD_SETUP

    paths = PLATFORMS.get(platform.system())
    if paths is None:
        print("WARNING: unsupported operating system " + platform.system())
        return EXIT_BAD_SETUP

    engine_root = Path(args.engine)
    project_path = Path(args.project)
    build_script = engine_root / paths["build"]
    editor_path = engine_root / paths["editor"]

    for required in (project_path, build_script, editor_path):
        if not required.exists():
            print("WARNING: path not found " + str(required))
            return EXIT_BAD_SETUP

    # Build
    if not args.skip_build and not build_editor(build_script, paths["ue_platform"], project_path):
        print("WARNING: build failed")
        return EXIT_FAILED

    # Run
    print("Running tests, the first launch can take several minutes...", flush=True)
    start_time = time.time()
    results = run_tests(editor_path, project_path, args.filter, not args.quiet)
    failed_count = print_summary(results, time.time() - start_time)

    # Zero results means the filter or module is wrong
    if len(results) == 0:
        print("WARNING: no tests ran, check the filter and that the test module loaded")
        return EXIT_FAILED

    return EXIT_FAILED if failed_count != 0 else EXIT_OK


if __name__ == "__main__":
    sys.exit(main())
