"""Give the bundled Sidra Pro faces a private family name.

Windows prefers an installed font over an embedded one of the same name, and some
installed builds use different line metrics. Usage: prepare_fonts.py <folder with
SidraPro-Regular.ttf and SidraPro-Bold.ttf>. Outlines and metrics are unchanged.
"""
from pathlib import Path
import struct, sys
ROOT=Path(__file__).resolve().parents[2]
NAMES=((b'Sidra Pro',b'Sidra SDI'),(b'SidraPro',b'SidraSDI'))
def checksum(data):
    data=data+b'\0'*(-len(data)%4);return sum(struct.unpack('>%dI'%(len(data)//4),data))&0xffffffff
def rename(data):
    data=bytearray(data);count=struct.unpack('>H',data[4:6])[0];tables={}
    for i in range(count):
        tag,_,offset,length=struct.unpack('>4sIII',data[12+16*i:28+16*i]);tables[tag]=(12+16*i,offset,length)
    entry,offset,length=tables[b'name'];table=bytes(data[offset:offset+length])
    for old,new in NAMES:
        table=table.replace(old,new).replace(old.decode().encode('utf-16-be'),new.decode().encode('utf-16-be'))
    if b'Sidra SDI'.decode().encode('utf-16-be') not in table:raise RuntimeError('Unexpected font name table.')
    data[offset:offset+length]=table;data[entry+4:entry+8]=struct.pack('>I',checksum(table))
    head=tables[b'head'][1];data[head+8:head+12]=b'\0'*4
    data[head+8:head+12]=struct.pack('>I',(0xB1B0AFBA-checksum(bytes(data)))&0xffffffff);return bytes(data)
if __name__=='__main__':
    for face in ('Regular','Bold'):
        (ROOT/'assets/fonts'/('SidraSDI-%s.ttf'%face)).write_bytes(rename((Path(sys.argv[1])/('SidraPro-%s.ttf'%face)).read_bytes()))
