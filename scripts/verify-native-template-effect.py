"""Run installed createTemplateEffect tests with the native alias and two padder paths."""
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
if __name__ == "__main__":
    subprocess.run([sys.executable, "-B", "-m", "unittest",
                    "tools.tests.test_game_template_effect_151a9390_installed"],
                   cwd=ROOT, check=True)
