from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from files import load_session
from live_dashboard import load_dashboard
from mil1553 import load_icd
from project_files import FILE_LABELS, ProjectFiles, startup_config
from shared_memory import SignalMemory


class ProjectFilesTests(unittest.TestCase):
    def test_startup_project_files_are_usable(self):
        project = ProjectFiles.load(startup_config())
        self.assertEqual(set(project.paths), set(FILE_LABELS))
        self.assertTrue(all(path.is_file() for path in project.paths.values()))
        self.assertTrue(load_session(project.paths["TestFile"]).tests)
        self.assertTrue(load_icd(project.paths["IcdFile"]).channels)
        memory = SignalMemory(project.paths["ShMemFile"])
        dashboard = load_dashboard(project.paths["LEDFile"])
        self.assertTrue(all(control.signal in memory.signals for _, _, group in dashboard for control in group))

    def test_stale_windows_path_and_explicit_override(self):
        with TemporaryDirectory() as temp:
            folder = Path(temp)
            config = folder / "EQUIPMENT_ATP_MANAGER.cfg"
            config.write_text('[FILES]\nTestFile="C:\\Moved Directory\\Suite.xml"\n')
            xml = folder / "xml"
            xml.mkdir()
            moved = xml / "Suite.xml"
            moved.touch()
            override = folder / "Override.xml"
            override.touch()
            self.assertEqual(startup_config(folder), config)
            self.assertEqual(ProjectFiles.load(config, folder=folder).paths["TestFile"], moved)
            self.assertEqual(ProjectFiles.load(config, {"TestFile": override}, folder=folder).paths["TestFile"],
                             override)


if __name__ == "__main__":
    unittest.main()
