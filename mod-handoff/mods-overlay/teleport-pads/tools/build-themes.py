"""Assemble themed pads from the user's local native scenery. No raster generation."""
from pathlib import Path
import struct, shutil, json, importlib.util
import argparse
parser=argparse.ArgumentParser(description="Build the other teleporter themes from your own extracted models and game data.")
parser.add_argument('--sources', type=Path, required=True, help='Folder containing statue, tower and cards extracted folders')
parser.add_argument('--levels', type=Path, required=True, help='Your local data/levels folder with shared texture WADs')
parser.add_argument('--wad-tool', type=Path, required=True, help='tpw-decomp/devtools/wad.py')
parser.add_argument('--output', type=Path, required=True, help='Same content output folder used by build-space.py')
args=parser.parse_args()
WORK=args.sources
OUT=args.output/'data/levels'
SPACE=OUT/'space/rides/telport'
spec=importlib.util.spec_from_file_location('native_wad',args.wad_tool)
wad=importlib.util.module_from_spec(spec);spec.loader.exec_module(wad)
u=lambda d,o:struct.unpack_from('<I',d,o)[0]
h=lambda d,o:struct.unpack_from('<H',d,o)[0]
f=lambda d,o:struct.unpack_from('<f',d,o)[0]

def visible_points(d,selected):
 nodes=u(d,0x70);out=[]
 def world(node,v):
  while node:
   m=struct.unpack_from('<16f',d,node+16)
   v=tuple(sum(v[k]*m[k*4+j] for k in range(3))+m[12+j] for j in range(3))
   node=u(d,node+4)
  return v
 for i in selected:
  p=nodes+i*160
  for j in range(h(d,p+0x5a)):
   g=u(d,p+0x6c)+j*16
   for k in range(h(d,g+6)):
    for index in struct.unpack_from('<3H',d,u(d,p+0x70)+(h(d,g+4)+k)*8+2):
     v=h(d,u(d,p+0x94)+index*2)
     out.append(world(p,tuple(f(d,u(d,p+0x60)+(v//4)*48+(v%4)*4+a*16) for a in range(3))))
 return out

def bounds(points):return [min(p[i] for p in points) for i in range(3)]+[max(p[i] for p in points) for i in range(3)]

def assemble(source,selected,stem,keep_size=False):
 d=bytearray(source);ns=u(d,0x70);before=bounds(visible_points(d,selected))
 size=[before[i+3]-before[i] for i in range(3)]
 scale=1.0 if keep_size else min(9.0/size[0],9.0/size[2],10.0615/size[1])
 offset=[5-(before[0]+before[3])*scale/2,-before[1]*scale,5-(before[2]+before[5])*scale/2]
 seen=set()
 for i in range(h(d,0x44)):
  p=ns+i*160
  for v in range(h(d,p+0x58)):
   for axis in range(3):
    at=u(d,p+0x60)+(v//4)*48+(v%4)*4+axis*16
    if at not in seen:struct.pack_into('<f',d,at,f(d,at)*scale);seen.add(at)
  # Keep native rotations and normals. Scale local geometry and every hierarchy
  # translation; apply the common centering offset at each root child.
  if i:
   for axis in range(3):
    at=p+64+axis*4
    struct.pack_into('<f',d,at,f(d,at)*scale+(offset[axis] if u(d,p+4)==ns else 0))
  for axis in range(6):struct.pack_into('<f',d,p+0x78+axis*4,f(d,p+0x78+axis*4)*scale)
  if i not in selected:struct.pack_into('<4H',d,p+0x58,0,0,0,0)
 after=bounds(visible_points(d,selected))
 assert after[0]>=-.001 and after[3]<=10.001 and after[2]>=-.001 and after[5]<=10.001,after
 struct.pack_into('<6f',d,0x80,*after)
 struct.pack_into('<6f',d,ns+0x78,*after)
 d[0x18:0x2c]=stem.encode().ljust(20,b'\0')
 # These pads use a static create sequence, with no source-building animation.
 # Keep the tower's native open-eye frame; its old animation names a missing blink image.
 for i in range(h(d,0x36)):
  info=u(d,0x54)+16*i
  if h(d,info+10)>1:
   struct.pack_into('<H',d,info+10,1)
   struct.pack_into('<I',d,info,u(d,info)&~1)
 return d,dict(original_bounds=before,uniform_scale=scale,final_bounds=after,selected_nodes=selected)

plans=[('jungle','statue','statue2', 'tpjgold',1260,254,'Golden Statue Teleporter',[1],True),
       ('hallow','tower','tower1','tphgate',2260,255,'Haunted Tower Teleporter',[1],False),
       ('fantasy','cards','_cards','tpfcard',4260,248,'Card Portal Teleporter',[2,3],False)]
report=[]
for theme,folder,original,stem,id,number,title,selected,keep in plans:
 assert 201<=number<256, 'Native DownloadedRideNumber upper bound is exclusive.'
 src=WORK/folder
 model=next(p for p in src.iterdir() if p.name.lower()==original.lower()+'.md2')
 data,details=assemble(model.read_bytes(),selected,stem,keep)
 target=OUT/theme/'rides'/stem;target.mkdir(parents=True,exist_ok=True)
 for suffix in ('','C'):(target/(stem+suffix+'.MD2')).write_bytes(data)
 for path in src.rglob('*'):
  if path.is_file() and path.parent.name.lower() in ('textures','stexture') and path.suffix.lower()=='.wct':
   dest=target/path.relative_to(src);dest.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(path,dest)
 materials=[]
 for i in range(h(data,0x36)):
  info=u(data,0x54)+16*i;name=data[u(data,info+12):].split(b'\0')[0].decode()
  materials.append(Path(name).stem+'.wct')
 for folder,archive in [('textures','sharetex.wad'),('stexture','ssharete.wad')]:
  own=next((p for p in target.iterdir() if p.is_dir() and p.name.lower()==folder),target/folder);own.mkdir(exist_ok=True)
  available={p.name.lower() for p in own.iterdir()}
  shared=args.levels/theme/archive
  raw=shared.read_bytes();entries={Path(e[0].replace('\\','/')).name.lower():e for e in wad.entries(raw)}
  for filename in materials:
   if filename.lower() not in available:
    assert filename.lower() in entries,(theme,folder,filename)
    e=entries[filename.lower()];(own/filename).write_bytes(wad.read_entry(raw,e[1],e[2],e[4]));available.add(filename.lower())
 (target/(stem+'.RSE')).write_bytes((SPACE/'telport.RSE').read_bytes().replace(b'telport',stem.encode()).replace(b'TELPORT',stem.upper().encode()))
 sam=(SPACE/'telport.sam').read_text(encoding='ascii').replace('Info.Id 3260',f'Info.Id {id}').replace('Info.DownloadedRideNumber 253',f'Info.DownloadedRideNumber {number}').replace('Info.Name "Teleport Pad"',f'Info.Name "{title}"')
 assert '\n---\n2\n---\n' in sam
 for name in (stem+'.sam','Easy_'+stem+'.sam'):(target/name).write_text(sam,encoding='ascii')
 for lang in ('English','American'):(target/(lang+'.txt')).write_text('NAME\n'+title+'\nSIGNA\nTELEPORT\nSIGNB\n\n',encoding='utf-16')
 details.update(theme=theme,title=title,id=id,download_number=number,footprint_cells=1)
 report.append(details)
(args.output/'themed-assets-report.json').write_text(json.dumps(report,indent=2))
print(json.dumps(report,indent=2))
