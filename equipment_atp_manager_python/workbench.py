"""Resolve sibling modules from the NIU workbench in the same checkout."""

from pathlib import Path
import sys


REPO = Path(__file__).resolve().parent.parent
REFERENCE = REPO / "tools" / "niu_spi_ate_workbench_with_expander"


def use_reference():
    if not (REFERENCE / "workbench_theme.py").is_file():
        raise RuntimeError(f"NIU workbench missing at {REFERENCE}. Launch from the full repository.")
    if str(REFERENCE) not in sys.path:
        sys.path.insert(0, str(REFERENCE))
