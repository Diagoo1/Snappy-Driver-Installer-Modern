"""Verify the bundled interface fonts before a source build."""
from pathlib import Path
import hashlib, json
ROOT=Path(__file__).resolve().parents[2]
def main():
    folder=ROOT/'assets/fonts'; provenance=json.loads((folder/'PROVENANCE.json').read_text('utf-8'))
    for name,digest in provenance['files'].items():
        path=folder/name
        if not path.exists() or hashlib.sha256(path.read_bytes()).hexdigest()!=digest:raise RuntimeError('Missing or modified bundled font asset: '+name)
    print('Font fingerprints verified.')
if __name__=='__main__':main()
