"""D4 Port Kit RC132. Convert supported scripts offline with Java 17 or compile trusted source with the Android NDK."""
import sys, re, os, zipfile, subprocess, tempfile, argparse, hashlib, io
from pathlib import Path
root = Path(__file__).resolve().parent

def require(test, message):
    if not test: raise ValueError(message)

def compiler(sdk):
    folder=Path(sdk).expanduser()
    match=list(folder.glob("toolchains/llvm/prebuilt/*/bin/clang++"+(".exe" if os.name=="nt" else "")))
    require(len(match)==1,"Use --ndk PATH to your Android NDK directory")
    return match[0]

# Intentionally restricted SHVDN input. All statements must be recognized.
def translate(src):
    code=re.sub(r'//[^\n]*|/\*.*?\*/',' ',src.read_text(encoding="utf-8-sig"),flags=re.S)
    grammar=(r'(?:\s*using\s+(?:System|GTA|GTA.Native)\s*;)*\s*'
        r'(?:public\s+)?(?:sealed\s+)?class\s+(\w+)\s*:\s*(?:GTA\.)?Script\s*{\s*'
        r'public\s+\1\s*\(\s*\)\s*{\s*(?:Interval\s*=\s*(\d+)\s*;\s*)?'
        r'Tick\s*\+=\s*(\w+)\s*;\s*}\s*'
        r'(?:(?:public|private|protected)\s+)?void\s+\3\s*\(\s*object\s+\w+\s*,\s*(?:System\.)?EventArgs\s+\w+\s*\)\s*{([^{}]*)}\s*}\s*')
    m=re.fullmatch(grammar,code)
    require(m,"Expected a single Script with Interval, Tick and one handler. See Sample.cs. Port other callbacks manually.")
    interval=int(m[2] or "0")
    require(interval<=3600000,"Interval out of range")
    names={"Game.Player.Handle":"player()","Game.Player.Character.Handle":"ped()","Game.Player.Character.CurrentVehicle.Handle":"vehicle()","true":"1","false":"0"}
    def arg(a):
        if a in names:return names[a]
        if re.fullmatch(r'-?(?:0|[1-9]\d{0,8})',a):return a
        if re.fullmatch(r'-?(?:0|[1-9]\d{0,6})(?:\.\d+)?[fF]',a):return 'bits('+a[:-1]+('.0' if '.' not in a else '')+'f)'
        raise ValueError("Unsupported argument: "+a[:64])
    # Only validated scalar signatures. Use C++ for other APIs and pointer arguments.
    functions={"SET_PLAYER_INVINCIBLE":"pb","SET_PLAYER_WANTED_LEVEL":"pib","SET_PLAYER_WANTED_LEVEL_NOW":"pb",
               "SET_PED_ARMOUR":"di","SET_VEHICLE_DIRT_LEVEL":"vf","SET_VEHICLE_FIXED":"v","CLEAR_PLAYER_WANTED_LEVEL":"p",
               "SET_VEHICLE_ENGINE_ON":"vbbb","SET_PED_CAN_RAGDOLL":"db","DISPLAY_RADAR":"b","SET_CLOCK_TIME":"iii",
               "SET_VEHICLE_ENGINE_HEALTH":"vf","SET_ENTITY_INVINCIBLE":"db","SET_TIME_SCALE":"f"}
    def emit(name,values):
        signature=functions.get(name)
        require(signature and len(signature)==len(values),"Unsupported signature "+name)
        args=[arg(v) for v in values]
        for t,v in zip(signature,args):
            ok={'p':v=="player()",'v':v=="vehicle()",'d':v=="ped()",'i':re.fullmatch('-?[0-9]+',v),'b':v in ('1','0'),'f':v.startswith("bits(")}
            require(ok[t],"Argument type for "+name+" should match "+signature)
        calls.add(name)
        return ('if(vehicle())' if 'v' in signature else '')+'call<'+name+'>('+','.join(args)+');'
    calls=set()
    statements=[]
    parts=m[4].split(';')
    require(not parts[-1].strip(),"Missing semicolon")
    for raw in parts[:-1]:
        s=re.sub(r'\s+','',raw)
        op=re.fullmatch(r'(?:GTA\.Native\.)?Function.Call\((?:GTA\.Native\.)?Hash\.([A-Z_0-9]+),(.+)\)',s)
        if op: statements.append(emit(op[1],op[2].split(',')));continue
        op=re.fullmatch(r'Game.Player.Character.Armor=(\d+)',s)
        if op:statements.append(emit("SET_PED_ARMOUR",["Game.Player.Character.Handle",op[1]]));continue
        op=re.fullmatch(r'Game.Player.IsInvincible=(true|false)',s)
        if op:statements.append(emit("SET_PLAYER_INVINCIBLE",["Game.Player.Handle",op[1]]));continue
        if s=="Game.Player.Character.CurrentVehicle.Repair()":
            statements.append(emit("SET_VEHICLE_FIXED",["Game.Player.Character.CurrentVehicle.Handle"]));continue
        raise ValueError("Unsupported C# statement: "+raw.strip()[:120])
    require(0<len(statements)<=64,"Expected 1 to 64 actions")
    return ('#include "d4.hpp"\nusing namespace d4;\nstatic bool init(){return api->lookup(PLAYER_PED_ID)&&api->lookup(PLAYER_ID)&&api->lookup(GET_VEHICLE_PED_IS_IN)&&'
            +'&&'.join('api->lookup('+name+')' for name in sorted(calls))+';}\n'
            'static void tick(){static long long due;auto time=api->milliseconds();if(time<due||!ped())return;due=time+'+str(interval)+';\n'
            +'\n'.join(statements)+'\n}\nD4_PLUGIN(init,tick)\n')

def shv_headers(path,work):
    with zipfile.ZipFile(path) as outer:
        nested=next((x for x in outer.infolist() if x.filename.endswith('/shv_sdk.zip')),None)
        if nested: require(nested.file_size<16000000,"SDK too big")
        payload=io.BytesIO(outer.read(nested)) if nested else path
        with zipfile.ZipFile(payload) as z:
            for fname in ['shv_shim.cpp','main.h','windows.h','fuel_api.h','natives.h','nativeCaller.h','types.h','enums.h']:
                key='shv_sdk/'+fname
                require(z.getinfo(key).file_size<=12000000,"Invalid SDK header")
                (work/fname).write_bytes(z.read(key))
    if os.name!="nt":(work/'Windows.h').write_bytes((work/'windows.h').read_bytes())

def inspect_so(path):
    """Inspect declared ABI and hash coverage. Never dlopen user binaries."""
    import struct
    require(1024<=path.stat().st_size<=24*1024*1024,'Expected a 1 KiB to 24 MiB shared library')
    data=path.read_bytes()
    def unpack(fmt,pos):
        size=struct.calcsize('<'+fmt)
        require(0<=pos<=len(data)-size,'Truncated ELF')
        return struct.unpack_from('<'+fmt,data,pos)
    require(data[:6]==b'\x7fELF\x02\x01' and unpack('HH',16)==(3,183),'Expected a little-endian Android ARM64 ELF shared library')
    start=unpack('Q',40)[0]
    stride,n,index=unpack('HHH',58)
    require(stride==64 and 3<=n<=2048 and index<n and start>=64,'Missing ELF sections')
    sections=[unpack('IIQQQQIIQQ',start+i*64) for i in range(n)]
    def block(s):
        off,size=s[4:6]
        require(off+size<=len(data),'Section outside file')
        return data[off:off+size]
    def name(table,i):
        end=table.find(b'\0',i,i+256)
        return table[i:end] if end>=0 else b''
    names=block(sections[index])
    funcs=set(); hashes=None; word=False; deps=[]
    for s in sections:
        if name(names,s[0])==b'.d4.required':
            require(hashes is None and 0<s[5]<=524288 and s[5]%8==0,'Invalid .d4.required')
            hashes={v for v, in struct.iter_unpack('<Q',block(s))}
        if s[1] not in (6,11):continue
        require(s[6]<n and sections[s[6]][1]==3,'Missing ELF string table')
        table=block(sections[s[6]])
        if s[1]==6:
            require(s[5]%16==0 and s[5]<=1048576,'Invalid dynamic table')
            deps.extend(name(table,val).decode('ascii','replace') for key,val in struct.iter_unpack('<QQ',block(s)) if key==1)
            continue
        require(s[9]==24 and s[5]%24==0 and 48<=s[5]<=24*32768 and len(table)<=2097152,'Invalid export table')
        for at,info,vis,ix,addr,size in struct.iter_unpack('<IBBHQQ',block(s)):
            if ix==0 or ix>=n or vis&3 not in (0,3):continue
            sec=sections[ix];delta=addr-sec[3]
            if sec[1]!=1 or not 0<=delta<=sec[5]-4 or sec[4]+sec[5]>len(data):continue
            symbol=name(table,at)
            if info in (18,34) and sec[2]&6==6:funcs.add(symbol)
            if info in (17,33) and sec[2]&6==2 and size==4 and symbol==b'd4_shv_v1':
                require(unpack('I',sec[4]+delta)==(1,),'Unsupported SHV version word')
                word=True
    if b'd4_plugin_v2' in funcs:abi='D4 plugin v2'
    else:
        require({b'plugin_init',b'plugin_tick'}<=funcs,'Missing D4 entry points')
        if word:abi='API 3 with version word'
        elif b'd4_shv_v1' in funcs:abi='SHV v1'
        else:
            require(b'shv: scripts registered: ' in data or b'D4-SHV-API3' in data,'No recognized API marker')
            abi='SHV API 3 shim'
    print(abi,'| touch',b'd4_touch_v1' in funcs,'| dependencies',', '.join(deps) or 'none')
    if b'ABI probe only' in data:print('Warning: this file identifies itself as an ABI probe only.')
    if hashes is None:
        print('No declared hash list. Engine coverage unverified.')
        return False
    coverage=[set(),set()]
    for row in (root/'ENGINE_SUPPORT.tsv').read_text(encoding='utf8').splitlines()[1:]:
        label,h,a,b=row.split('\t')
        for i,flag in enumerate((a,b)):
            if flag=='yes':coverage[i].add(int(h,16))
    for title,known in zip(('1.61.1','1.73.0'),coverage):
        missing=hashes-known
        print(title,len(hashes)-len(missing),'of',len(hashes),'declared hashes available', ' '.join(hex(h) for h in sorted(missing)[:16]))
    return all(hashes<=known for known in coverage)

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('input',nargs='+',type=Path,help='One script or ZIP for .d4p, or source files for .so')
    p.add_argument('--ndk',default=os.getenv('ANDROID_NDK_HOME',''),help='Path to the NDK for native builds')
    p.add_argument('--shv-sdk',type=Path,help="Original SO loader example.zip or shv_sdk.zip")
    p.add_argument('--emit',type=Path,help='Output only the translated C++ for one C# script')
    p.add_argument('-o',type=Path,help='New output file ending in .d4p or .so')
    p.add_argument('--ini',type=Path,help='Settings for one loose PC script')
    p.add_argument('--inspect',action='store_true',help='Check an Android .so or PC script with the D4 importer without executing it')
    p.add_argument('--tick',action='store_true',help='Translate a recognized periodic callback using Java 17. Use --emit to review C++')
    p.add_argument('--require-both',action='store_true',help='Require a complete declared native list supported by both engines')
    a=p.parse_args()
    if a.inspect and len(a.input)==1 and a.input[0].suffix.lower()=='.so':
        require(not (a.emit or a.o or a.tick or a.ini or a.shv_sdk),'Inspection takes one library and no output')
        both=inspect_so(a.input[0])
        require(not a.require_both or both,'Cannot confirm all declared hashes on both engines')
        return
    if a.require_both:require(a.o and a.o.suffix.lower()=='.so' and not a.emit,'Use --require-both with a .so output or --inspect on a .so')
    if a.inspect or a.tick:
        require(a.inspect!=a.tick and len(a.input)==1 and not a.shv_sdk,'Choose one input and one mode')
        require(not (a.o and a.emit),'Choose one output')
        src=a.input[0].resolve()
        require(src.suffix.lower() in ('.cs','.vb','.asi','.dll','.zip','.d4p'),'Unsupported input')
        require(not (a.ini and src.suffix.lower()=='.zip'),'Put the INI inside the ZIP')
        args=['java','-Xmx192m','-cp',str(root/'converter.jar'),'com.thegwchr.fuzzy.Kit88',str(src),'--inspect' if a.inspect else '--tick']
        if a.ini:args.append(str(a.ini.resolve()))
        if a.inspect:
            require(not (a.o or a.emit),'Inspection takes no output file')
            subprocess.run(args,check=True)
            return
        require(a.emit or (a.o and a.o.suffix.lower()=='.so'),'Use --tick with --emit Output.cpp or -o Output.so')
        require(a.emit or src.suffix.lower() in ('.cs','.vb'),'Use --emit and review generated C++ before building a binary or ZIP conversion')
        generated=subprocess.check_output(args)
        if a.emit:
            require(a.emit.suffix.lower()=='.cpp','Use a .cpp filename')
            with a.emit.open('xb') as f:f.write(generated)
            return
    if a.o and a.o.suffix.lower()=='.d4p':
        require(len(a.input)==1 and not a.shv_sdk and not a.emit and not a.o.exists(),'Choose one input and an unused output')
        src=a.input[0].resolve()
        require(src.suffix.lower() in ('.asi','.dll','.zip','.cs','.vb'),'Choose a DLL, ASI, CS, VB or ZIP file')
        require(not (a.ini and src.suffix.lower()=='.zip'),'Put the INI inside the ZIP')
        args=['java','-Xmx192m','-cp',str(root/'converter.jar'),'com.thegwchr.fuzzy.Kit88',str(src),str(a.o.resolve())]
        if a.ini: args.append(str(a.ini.resolve()))
        subprocess.run(args,check=True)
        return
    require(a.tick or not a.ini,'--ini requires D4P output')
    sources=[s.resolve() for s in a.input]
    require(all(s.suffix.lower() in ('.cs','.cpp','.cc','.cxx','.vb') and s.is_file() for s in sources),"Use source, not a compiled mod.")
    with tempfile.TemporaryDirectory() as tmp:
        w=Path(tmp)
        if a.tick:
            src=w/'port.cpp';src.write_bytes(generated);sources=[src]
        elif any(s.suffix.lower()=='.vb' for s in sources):
            raise ValueError("Use --tick with one VB script")
        elif any(s.suffix.lower()=='.cs' for s in sources):
            require(len(sources)==1 and not a.shv_sdk and sources[0].stat().st_size<131072,'One C# file only')
            text=translate(sources[0])
            if a.emit:
                with a.emit.open('x',encoding='utf8') as f:f.write(text)
                return
            src=w/'port.cpp';src.write_text(text,encoding='utf8');sources=[src]
        else: require(not a.emit,"--emit needs one C# file")
        require(a.o and re.fullmatch(r'[A-Za-z0-9_][A-Za-z0-9_. -]{0,55}\.so',a.o.name) and not a.o.exists(),"Choose an unused -o Name.so")
        flags=['--target=aarch64-linux-android29','-std=c++17','-O2','-shared','-fPIC','-fvisibility=hidden','-fno-rtti','-fno-exceptions','-Wl,--no-undefined','-Wl,-z,max-page-size=16384','-Wl,-s','-static-libstdc++','-I',root]
        if a.shv_sdk:
            shv_headers(a.shv_sdk,w)
            flags+=['-I',w,'-ffreestanding','-fno-threadsafe-statics','-Dthrow=(void)']
            sources.append(w/'shv_shim.cpp')
        cc=compiler(a.ndk)
        so=w/'plugin.so'
        subprocess.run([cc,*flags,*sources,'-o',so],check=True)
        nm=cc.with_name("llvm-nm"+cc.suffix)
        exports={l.split()[-1] for l in subprocess.check_output([nm,'-D','--defined-only',so],text=True).splitlines() if l.strip()}
        required={'plugin_init','plugin_tick'}|(set() if a.shv_sdk else {'d4_shv_v1'})
        require("d4_plugin_v2" in exports or required<=exports,"Missing ABI exports "+str(required-exports))
        both=inspect_so(so)
        require(not a.require_both or both,'Cannot confirm all declared hashes on both engines')
        binary=so.read_bytes()
        if a.shv_sdk:require(b'shv: scripts registered: ' in binary,"Unrecognized SDK build")
        with a.o.open('xb') as out:out.write(binary)
        print("Android ARM64",a.o,hashlib.sha256(binary).hexdigest())
if __name__=="__main__":
    try:main()
    except (ValueError,KeyError,OSError,zipfile.BadZipFile,subprocess.CalledProcessError) as e:sys.exit(str(e))
