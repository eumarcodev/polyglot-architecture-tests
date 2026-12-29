import subprocess
from pathlib import Path

SOURCE = Path(__file__).parents[1] / "src"


# import-linter does not see modules in a directory without __init__.py.
def test_every_source_directory_is_a_package():
    package = SOURCE / "shop"
    directories = {
        folder
        for path in package.rglob("*.py")
        if "__pycache__" not in path.parts
        for folder in path.parents
        if folder.is_relative_to(package)
    }
    missing = sorted(str(d.relative_to(SOURCE)) for d in directories if not (d / "__init__.py").exists())

    assert not missing, f"directories without __init__.py: {', '.join(missing)}"


def test_architecture_contracts():
    result = subprocess.run(["lint-imports", "--no-cache"], capture_output=True, text=True)

    assert result.returncode == 0, result.stdout + result.stderr
