"""The tools and checks are scripts, not a package: put them on the path."""

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
for folder in ("tools", "tools/checks", "tools/site"):
    sys.path.insert(0, str(ROOT / folder))
