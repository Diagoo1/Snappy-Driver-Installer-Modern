import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


class TranslationTests(unittest.TestCase):
    def test_translations_never_carry_lines_of_another_text(self):
        for path in (ROOT / "i18n").glob("*.json"):
            messages = json.loads(path.read_text(encoding="utf-8")).get("messages")
            if not isinstance(messages, dict):
                continue
            for key, value in messages.items():
                self.assertEqual(key.count("\n"), value.count("\n"), f"{path.name}: {key!r}")


    def test_main_screens_are_maintained_in_every_language(self):
        root=ROOT
        screens=json.loads((root/'tools/i18n/screen_translations.json').read_text('utf-8'));keys=screens['keys']
        rejected=json.loads((root/'tools/i18n/rejected_translations.json').read_text('utf-8'))
        for path in (root/'i18n').glob('*.json'):
            if path.stem in ('index','source-catalog','english','arabic'):continue
            messages=json.loads(path.read_text('utf-8'))['messages'];texts=screens[path.stem]
            self.assertEqual(len(keys),len(texts),path.stem)
            for key,text in zip(keys,texts):self.assertEqual(messages.get(key),text,(path.stem,key))
            # Different commands never share one text by accident.
            for group in (('Drivers','Diagnostics','Driver packages','Settings'),('Pause download','Resume download'),('Warnings','Recommended','Selected')):
                self.assertEqual(len(group),len({messages[key] for key in group}),(path.stem,group))
            maintained=set(json.loads((root/'tools/i18n/signature_translations.json').read_text('utf-8')).get(path.stem,{}))
            for key in ('Power Options','Graphics adapters','Portable library'):
                wrong=rejected.get(path.stem,{}).get(key)
                if wrong and key not in maintained:self.assertNotEqual(messages.get(key),wrong,(path.stem,key))

if __name__ == "__main__":
    unittest.main()
