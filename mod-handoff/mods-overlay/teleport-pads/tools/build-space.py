from pathlib import Path
import struct, shutil, json, datetime
import argparse
parser=argparse.ArgumentParser(description="Build Space teleporter from your locally extracted Gold obelisk and service script.")
parser.add_argument('--source', type=Path, required=True, help='Extracted obelisk folder')
parser.add_argument('--service-script', type=Path, required=True, help='Locally supplied spapods.RSE service script')
parser.add_argument('--output', type=Path, required=True, help='Output teleport-pads content folder')
args=parser.parse_args()
SOURCE=args.source
TARGET=args.output/'data/levels/space/rides/telport'
TARGET.mkdir(parents=True,exist_ok=True)
u32=lambda d,o:struct.unpack_from('<I',d,o)[0]
u16=lambda d,o:struct.unpack_from('<H',d,o)[0]
def model(data):
 d=bytearray(data); nodes=u32(d,0x70)
 d[0x18:0x2c]=b'telport'.ljust(20,b'\0')
 # Keep the plinth. Remove the tower's material group, leaving its base group.
 body=nodes+160
 # The original ground quad becomes an orange square beside the shortened model.
 # Keep its root and child links, but remove the quad's draw faces.
 struct.pack_into('<H',d,nodes+0x5a,0)
 struct.pack_into('<H',d,body+0x5a,1)
 # Move and widen both native cap states. Their points are in the body's coordinates.
 for i in (6,7):
  p=nodes+i*160;vs=u32(d,p+0x60)
  for v in range(u16(d,p+0x58)):
   for axis in range(3):
    at=vs+(v//4)*48+(v%4)*4+axis*16
    value=struct.unpack_from('<f',d,at)[0]
    struct.pack_into('<f',d,at,(value-47.93077)+8.0 if axis==1 else value*2.5)
  struct.pack_into('<6f',d,p+0x78,-3.02,8.0,-3.02,3.02,10.1,3.02)
 # Keep four original lightning planes clustered round the shortened base.
 for i in (2,3,4,5):
  p=nodes+i*160
  struct.pack_into('<f',d,p+16+13*4,6.0)
 struct.pack_into('<6f',d,body+0x78,-4.01,-.05,-4.01,4.01,10.2,4.01)
 # One cap state is enough for the static pad; avoid coincident faces.
 struct.pack_into('<H',d,nodes+7*160+0x5a,0)
 return d
for path in SOURCE.rglob('*'):
 if path.is_file() and path.parent.name.lower() in ('textures','stexture'):
  dest=TARGET/path.relative_to(SOURCE);dest.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(path,dest)
for suffix in ('','C'):
 p=SOURCE/'_OBELISK.MD2'
 (TARGET/('telport'+suffix+'.MD2')).write_bytes(model(p.read_bytes()))
(TARGET/'telport.RSE').write_bytes(args.service_script.read_bytes().replace(b'spapods',b'telport').replace(b'SPAPODS',b'TELPORT'))
sam='''Info.Id 3260
Info.DownloadedRideNumber 253
Info.Name "Teleport Pad"
Info.IsChoosable 1
Info.WhichUIType 1
Info.HasQueue 0
Info.OverwritePriority 5
Info.PreviewAnimType "m"
Info.PreviewAnimNum 1
Info.Shape
---
2
---
Research.Category 0
Research.Group 0
Upgrades[0].CostOfResearch 0
Upgrades[0].CostOfUpgrade 500
Upgrades[0].InitCapacity 8
Upgrades[0].WearRate 0
Upgrades[0].InitDuration 2
Upgrades[0].InitSpeed 50
UsageInfo.MinCapacity 8
UsageInfo.MaxCapacity 8
UsageInfo.InitPricePerUse 0
UsageInfo.InitCostOfGoods 0
UsageInfo.ShopType 3
UsageInfo.ExcitementLevel 50
UsageInfo.RequiresTeleport 1
UsageInfo.CannotRide 1
UsageInfo.RideHandlesSprite 0
UsageInfo.NumSimultAnims 1
UsageInfo.EntryCellStandPosX 0.5
UsageInfo.EntryCellStandPosY 0.5
UsageInfo.ExitCellAppearPosX 0.5
UsageInfo.ExitCellAppearPosY 0.5
'''
for name in ('telport.sam','Easy_telport.sam'):(TARGET/name).write_text(sam,encoding='ascii')
for lang in ('English','American'):(TARGET/(lang+'.txt')).write_text('NAME\nTeleport Pad\nSIGNA\nTELEPORT\nSIGNB\n\n',encoding='utf-16')
print(TARGET)
