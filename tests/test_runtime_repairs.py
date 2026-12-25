import hashlib
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SOURCES = ROOT/'vendor' if (ROOT/'vendor/origin-upstream/source/matcher.cpp').exists() else ROOT/'.review'

class RuntimeRepairs(unittest.TestCase):
    def test_generated_compatibility_sources_match_reviewed_patches(self):
        changes = json.loads((ROOT/'tools/integration/patches.json').read_text())['changes']
        lock = json.loads((ROOT/'tools/integration/source-lock.json').read_text())['origin']['gitBlobs']
        for file in ('source/common.cpp', 'source/indexing.cpp', 'source/enum.cpp', 'source/matcher.cpp', 'source/matcher.h'):
            raw = (SOURCES/'origin-upstream'/file).read_bytes()
            digest = hashlib.sha1(b'blob '+str(len(raw)).encode()+b'\0'+raw).hexdigest()
            self.assertEqual(digest, lock[file])
            expected = raw.decode('latin1').replace('\r\n','\n')
            for change in changes:
                if change['file'] == file:
                    self.assertEqual(expected.count(change['old']), change['count'])
                    expected = expected.replace(change['old'],change['new'])
            actual = (SOURCES/'origin-patched'/file).read_bytes().decode('latin1').replace('\r\n','\n')
            self.assertEqual(expected,actual)

    def test_matcher_algorithm_has_only_the_unlisted_build_repair(self):
        table = re.compile(r'(const (?:int |char \*)nts\w*\[NUM_DECS\]=\s*\{)(.*?)(\n\};)', re.S)
        read = lambda folder, name: (SOURCES/folder/'source'/name).read_bytes().decode('latin1').replace('\r\n','\n')
        original, patched = read('origin-upstream','matcher.cpp'), read('origin-patched','matcher.cpp')
        repairs = [c for c in json.loads((ROOT/'tools/integration/patches.json').read_text())['changes'] if 'SDIO Modern repair: an unlisted build number' in c['new']]
        self.assertEqual(len(repairs),1)
        # The original lookup and its fallback stay; the repair only runs between them.
        head, tail = repairs[0]['old'].split('\n',1)
        self.assertTrue(repairs[0]['new'].startswith(head+'\n') and repairs[0]['new'].endswith(tail))
        self.assertEqual(table.sub(r'\1\3',original), table.sub(r'\1\3',patched).replace(repairs[0]['new'],repairs[0]['old']))
        # Every table has one row per Windows build, as many as the header declares.
        declared = int(re.search(r'#define NUM_DECS (\d+)\*6', read('origin-patched','matcher.h')).group(1))
        rows = [len(re.findall(r'^\s*(?:"nt|\d+,)', body, re.M)) for _, body, _ in table.findall(patched)]
        self.assertEqual(rows, [declared]*5)
        self.assertIn('"ntamd64.10.0...26300"', patched)

    def test_first_start_keeps_default_library_folders(self):
        # QDir('') is the current folder and always exists; an unset path must not replace the defaults.
        window = (ROOT/'src/main_window.cpp').read_text(encoding='utf-8')
        for name in ('savedDrivers', 'savedIndexes'):
            self.assertIn('if(!%s.isEmpty() && QDir(%s).exists())' % (name, name), window)

if __name__ == '__main__':
    unittest.main()
