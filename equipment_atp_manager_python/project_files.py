"""Resolve a project configuration and its XML files as a single selection."""

from dataclasses import dataclass
from pathlib import Path, PureWindowsPath
import re

from files import Configuration


PROJECT = Path(__file__).resolve().parent
FILE_LABELS = {
    "TestFile": "Test sequence",
    "IcdFile": "1553 ICD",
    "ShMemFile": "Shared memory",
    "LEDFile": "Dashboard",
}


def startup_config(folder=PROJECT):
    preferred = folder / "EQUIPMENT_ATP_MANAGER.cfg"
    if preferred.is_file():
        return preferred
    local = tuple(folder.glob("*.cfg"))
    return local[0] if len(local) == 1 else None


def xml_name(name):
    return re.sub(r"\s*\(\d+\)(?=\.xml$)", "", name.casefold())


@dataclass(frozen=True)
class ProjectFiles:
    config: Configuration
    paths: dict[str, Path | None]

    @classmethod
    def load(cls, config_path, overrides=None, folder=PROJECT):
        config = Configuration(config_path)
        overrides = overrides or {}
        paths = {}
        for key in FILE_LABELS:
            if key in overrides:
                paths[key] = Path(overrides[key]).resolve() if overrides[key] else None
                continue
            configured = config.resource(key)
            if configured is None or configured.is_file():
                paths[key] = configured
                continue
            basename = PureWindowsPath(str(configured)).name
            for directory in dict.fromkeys((config.path.parent / "xml", folder / "xml")):
                direct = directory / basename
                if direct.is_file():
                    configured = direct
                    break
                candidates = [path for path in directory.glob("*")
                              if path.is_file() and xml_name(path.name) == xml_name(basename)]
                if len(candidates) == 1:
                    configured = candidates[0]
                    break
            paths[key] = configured
        return cls(config, paths)
