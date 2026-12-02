#!/usr/bin/env python3
"""Render this checkout's default template as an installed candidate, build and run it."""
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import tomllib


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mcpp", default="mcpp")
    parser.add_argument("--toolchain", default="llvm@23.1.3")
    parser.add_argument("--template")
    parser.add_argument("--index", type=Path)
    args = parser.parse_args()

    root = Path(__file__).resolve().parents[1]
    metadata = tomllib.loads((root / "mcpp.toml").read_text())["package"]
    namespace, name, version = metadata["namespace"], metadata["name"], metadata["version"]
    identity = namespace + "." + name
    home = Path(os.environ.get("MCPP_HOME", Path.home() / ".mcpp")).resolve()

    with tempfile.TemporaryDirectory(prefix=name + "-template-") as directory:
        temporary = Path(directory)
        package = home / "registry/data/xpkgs" / (namespace + "-x-" + name) / version
        shutil.copytree(root, package, ignore=shutil.ignore_patterns(
            ".git", ".local", "target", ".mcpp", ".xlings", ".candidate-index", "__pycache__",
            "mcpp.lock", "compile_commands.json", "mcpp-2026.*"))
        index = home / "indices/mcpplibs/pkgs/mwrap"
        index.mkdir(parents=True, exist_ok=True)
        entry = '{url="https://example.invalid/candidate.tar.gz",sha256="fixture"}'
        descriptor = ('package={spec="1",namespace=' + json.dumps(namespace) + ',name=' + json.dumps(name) +
                      ',description="Installed template fixture",type="package",mcpp="mcpp.toml",xpm={')
        descriptor += ",".join(platform + "={[" + json.dumps(version) + "]=" + entry + "}"
                               for platform in ("linux", "macosx", "windows")) + "}}\n"
        (index / (identity + ".lua")).write_text(descriptor)

        env = dict(os.environ, MCPP_HOME=str(home))
        selector = identity + "@" + version
        for command in ([args.mcpp, "new", "--list-templates", selector],
                        [args.mcpp, "new", "quickstart", "--template",
                         selector + (":" + args.template if args.template else "")]):
            print("+", " ".join(command), flush=True)
            subprocess.run(command, cwd=temporary, env=env, check=True)

        project = temporary / "quickstart"
        manifest = project / "mcpp.toml"
        text = manifest.read_text()
        dependency = tomllib.loads(text)["dependencies"]
        for segment in identity.split("."):
            dependency = dependency[segment]
        options = {"version": dependency} if isinstance(dependency, str) else dependency
        assert options["version"] == version, options
        replacement = '{ path = ' + json.dumps(package.as_posix())
        if options.get("features"):
            replacement += ', features = ' + json.dumps(options["features"])
        replacement += ' }'
        lines = text.splitlines()
        matches = [i for i, line in enumerate(lines) if line.startswith(identity + " =")]
        assert len(matches) == 1, "expected one unquoted qualified dependency from self.name"
        lines[matches[0]] = identity + " = " + replacement
        manifest.write_text("\n".join(lines) + "\n")

        for command in ([args.mcpp, "build", "--toolchain", args.toolchain, "--strict"],
                        [args.mcpp, "run", "--toolchain", args.toolchain]):
            print("+", " ".join(command), flush=True)
            subprocess.run(command, cwd=project, env=env, check=True)


if __name__ == "__main__":
    main()
