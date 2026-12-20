#!/usr/bin/env python3
"""Prepare personal Spell Sword APK for Vita. Python 3.8+ and FFmpeg."""
import argparse, hashlib, pathlib, shutil, subprocess, tempfile, zipfile, sys
APK_SHA='d1b5e856d759022a434b6aea4af4b8828e2bea0cd32eabf2694b258531ce5fa0'
SO_SHA='a0ab92a9a27a6d5e8d39fcbaa03e0b87e23a9fea61d8ffa17ce863358707416c'
TRACKS=['menu','bgm_a_fight','cave','dragons','magma']
EFFECTS=[str(i) for i in range(1,22) if i!=15]
def sha(p): return hashlib.sha256(p.read_bytes()).hexdigest()
def main():
 p=argparse.ArgumentParser(description=__doc__); p.add_argument('apk',type=pathlib.Path); p.add_argument('--output',type=pathlib.Path,default=pathlib.Path('spellsword')); a=p.parse_args()
 out=a.output.resolve(); apk=a.apk.resolve()
 if out.exists(): raise ValueError('Output already exists; choose a new directory to protect existing saves.')
 if sha(apk)!=APK_SHA: raise ValueError('Unsupported APK: SHA-256 mismatch. Use the verified 1.0.5 armeabi build.')
 ff=shutil.which('ffmpeg')
 if not ff: raise ValueError('FFmpeg not found on PATH.')
 out.parent.mkdir(parents=True,exist_ok=True)
 with tempfile.TemporaryDirectory(prefix='spellsword-',dir=out.parent) as tmp:
  root=pathlib.Path(tmp)/'spellsword'; root.mkdir(); assets=root/'original-assets'; assets.mkdir(); pcm=root/'audio-pcm'; pcm.mkdir()
  shutil.copyfile(apk,root/'game.apk')
  with zipfile.ZipFile(apk) as z:
   if z.testzip() is not None: raise ValueError('Corrupt APK')
   so=root/'libspellsword.so'; so.write_bytes(z.read('lib/armeabi/libspellsword.so'))
   if so.stat().st_size!=7264808 or sha(so)!=SO_SHA: raise ValueError('Unexpected ARM library')
   seen=set()
   for n in z.namelist():
    if not n.startswith('assets/') or n.endswith('/'): continue
    name=n.rsplit('/',1)[-1]
    if name.casefold() in seen or name in ('.','..') or any(c in name for c in ':\\'): raise ValueError('Unsafe or duplicate asset name')
    seen.add(name.casefold()); (assets/name).write_bytes(z.read(n))
   if len(seen)!=172: raise ValueError('Unexpected asset count')
  total=0
  for name in TRACKS+EFFECTS:
   src=assets/(name+'.mp3'); dst=pcm/(name+'.mp3.pcm')
   subprocess.run([ff,'-nostdin','-v','error','-y','-i',str(src),'-ac','2','-ar','48000','-c:a','pcm_s16le','-f','s16le',str(dst)],check=True)
   size=dst.stat().st_size
   if not size or size%4: raise ValueError('Invalid PCM: '+name)
   if name in EFFECTS:
    total+=size
    if size>1048576 or total>4194304: raise ValueError('Effect cache limit exceeded')
   print(dst.name,size)
  (root/'files'/'Contents'/'Resources').mkdir(parents=True); (root/'external').mkdir()
  if out.exists(): raise ValueError('Output appeared during extraction; refusing overwrite')
  root.rename(out)
 print('OK: 199 game files prepared in',out)
if __name__=='__main__':
 try: main()
 except (OSError,ValueError,KeyError,zipfile.BadZipFile,subprocess.CalledProcessError) as e: print('ERROR:',e,file=sys.stderr); sys.exit(1)
