# Run in the source folder just before dh_install: takes files Qt 6.12 no longer has out of the
# packing lists, gives new development files to the -dev packages, and reports everything.
import glob,os,re,sys,fnmatch
m=sys.argv[1]; T='debian/tmp/'
if not os.path.isdir(T): sys.exit()
arch='x86_64-linux-gnu'
def exp(p): return p.replace('${DEB_HOST_GNU_TYPE}','x86_64-linux-gnu').replace('${DEB_HOST_MULTIARCH}',arch).replace('${env:DEB_HOST_MULTIARCH}',arch)
def braces(p):
    q=re.search(r'\{([^{}$]*,[^{}]*)\}',p)
    return [p] if not q else [z for o in q[1].split(',') for z in braces(p[:q.start()]+o+p[q.end():])]
files=[os.path.relpath(os.path.join(d,f),T) for d,_,fs in os.walk(T) for f in fs]
files+= [os.path.relpath(os.path.join(d,x),T) for d,ds,_ in os.walk(T) for x in ds if os.path.islink(os.path.join(d,x))]
taken=set(); owner={}
def match(p):
    r=[]
    for b in braces(exp(p)):
        b=b.removeprefix(T)
        r+= glob.glob(T+b)+glob.glob(b)
    return r
for f in glob.glob('debian/*.install'):
    keep=[]
    for l in open(f):
        s=l.split('#')[0].strip()
        if not s or l.startswith('#!'): keep.append(l); continue
        s2=re.sub(r'^\[[^]]*\]\s*','',s); s2=re.sub(r'\s*<[^>]*>$','',s2); p=s2.split()[0]
        r=match(p)
        if not r:
            if '[' in s.split()[0]: keep.append(l)
            else: print('DROPPED',f[7:],p)
            continue
        for x in r:
            if x.startswith(T):
                x=x[len(T):]; taken.add(x); owner.setdefault(os.path.dirname(x) if not os.path.isdir(T+x) else x.rstrip('/'),f[7:-8])
                if os.path.isdir(T+x): taken.update(y for y in files if y.startswith(x+'/'))
        keep.append(l)
    x=os.access(f,os.X_OK); open(f,'w').writelines(keep)
ni=[l.strip().removeprefix('./') for l in open('debian/not-installed')] if os.path.exists('debian/not-installed') else []
ni=[exp(x) for x in ni if x and x[0]!='#']
skip=lambda y:any(fnmatch.fnmatch(y,n) or fnmatch.fnmatch(y,n+'/*') for n in ni)
dev=f'qt6-{m}-dev'; priv=f'qt6-{m}-private-dev'
have=lambda p: re.search(rf'^Package: {p}$',open('debian/control').read(),re.M)
add={}
for y in sorted(files):
    if y in taken or skip(y): continue
    if re.search(r'/qt6/(qml|plugins)/',y) or re.search(r'\.so\.6',y):
        if '.so.6' in y: k='libqt6quickcontrols2-6' if 'QuickControls2' in y else 'qml6-module-qtquick-tooling' if 'DesignSupport' in y else '?'
        elif 'QtQml/DesignSupport' in y: k='qml6-module-qtquick-tooling'
        else:
            d=os.path.dirname(y)
            while d and d not in owner: d=os.path.dirname(d)
            k=owner.get(d,'?') if '/qt6/' in d else '?'
        print('NEW',k,y); add.setdefault(k,[]).append(y); continue
    if re.search(r'/6\.12\.\d+/|cmake/[^/]*Private/|_private\.pri$|Private\.json$|_private',y): k=priv if have(priv) else dev
    elif re.search(r'^usr/include|/cmake/|/pkgconfig/|/mkspecs/|/modules/|/metatypes/|\.prl$|\.so$|\.a$|/sbom/|protocols/|/examples/|usr/share/doc',y): k=dev
    elif re.search(r'^usr/lib/qt6/(bin|libexec)/|^usr/bin/',y): k=f'qt6-{m}-dev-tools' if have(f'qt6-{m}-dev-tools') else dev
    else: k='?'
    if '/examples/' in y or '/sbom/' in y or 'share/doc' in y or 'qt6/doc' in y: k='skip'
    print('NEW',k,y)
    add.setdefault(k,[]).append(y)
for k,v in add.items():
    if k in('?','skip'): continue
    if have(k):
        with open(f'debian/{k}.install','a') as o: o.writelines(y+'\n' for y in v)
