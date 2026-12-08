import json, re, shutil, subprocess, tempfile, threading
from pathlib import Path
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

ROOT = Path(__file__).resolve().parent.parent
WEB = Path(__file__).resolve().parent
WORK = Path(tempfile.mkdtemp(prefix='inventory-demo-'))
LOCK = threading.Lock()
EXE = WORK / 'inventory'

def run_menu(lines):
    result = subprocess.run([str(EXE)], input='\n'.join(map(str,[1,*lines,0]))+'\n', text=True, capture_output=True, cwd=WORK, timeout=120)
    if result.returncode: raise ValueError('C++ program exited with an error.')
    if not re.search(r'\d+ products loaded successfully', result.stdout): raise ValueError('Dataset could not be loaded.')
    return result.stdout

def products(output):
    return [dict(id=a,name=b,category=c,price=d,quantity=e) for a,b,c,d,e in re.findall(r'(?m)^ID: (.*)\nName: (.*)\nCategory: (.*)\nPrice: \$(.*)\nQuantity: (.*)$',output)]

def timings(output):
    return [dict(name=a.strip(),time=float(b)) for a,b in re.findall(r'(?m)^((?:Linear|Binary|Hash|Insertion Sort|Merge Sort|Quick Sort|Heap Sort)[^\n:]*):\s*([0-9.]+) microseconds',output)]

def field(data,key,token=False):
    v=str(data.get(key,'')).strip()
    if not v or len(v)>200 or any(c in v for c in '\r\n\x00') or (token and any(c.isspace() for c in v)): raise ValueError('Invalid '+key)
    return v

def number(data,key,integer=False):
    import math
    v=field(data,key,True)
    x=int(v) if integer else float(v)
    if not math.isfinite(x) or x<0 or x>2147483647: raise ValueError('Invalid '+key)
    return str(x)

def action(d):
    op=d.get('op')
    if op=='load': lines=[]
    elif op=='search': lines=[4,field(d,'id',True)]
    elif op=='sort':
        n=int(number(d,'n',True)); by=d.get('by')
        if n<1 or n>1000000 or by not in ('price','name'): raise ValueError('Invalid sorting selection')
        lines=[8,1 if by=='price' else 2,n]
    elif op=='add': lines=[3,field(d,'id',True),field(d,'name'),field(d,'category'),number(d,'price'),number(d,'quantity',True)]
    elif op=='update':
        key=d.get('field')
        if key not in ('price','quantity'): raise ValueError('Invalid update field')
        lines=[5,field(d,'id',True),1 if key=='price' else 2,number(d,'value',key=='quantity')]
    elif op=='delete': lines=[6,field(d,'id',True)]
    else: raise ValueError('Unknown operation')
    with LOCK:
        # Preflight avoids feeding extra menu choices if an ID is missing or duplicated.
        if op in ('add','update','delete'):
            check=run_menu([4,d['id'].strip()]); exists=bool(products(check))
            if op=='add' and exists: raise ValueError('Product already exists.')
            if op!='add' and not exists: raise ValueError('Product not found.')
        out=run_menu(lines)
        count=int(re.search(r'(\d+) products loaded successfully',out)[1])
        if op in ('add','update','delete'):
            if not re.search(r'(?:added|updated|deleted) and saved',out,re.I): raise ValueError('Save was not confirmed by C++: '+out[-1500:])
            count+= (1 if op=='add' else -1 if op=='delete' else 0)
    return dict(count=count,products=products(out),timings=timings(out),output=out,ok=True)

class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        if self.path not in ('/','/index.html'): self.send_error(404); return
        body=(WEB/'index.html').read_bytes(); self.send_response(200); self.send_header('Content-Type','text/html; charset=utf-8'); self.end_headers(); self.wfile.write(body)
    def do_POST(self):
        if self.path!='/api': self.send_error(404); return
        try:
            size=int(self.headers.get('Content-Length','0'))
            if not 0<size<8192: raise ValueError('Invalid request size')
            data=action(json.loads(self.rfile.read(size))); status=200
        except (ValueError, subprocess.TimeoutExpired, OSError) as exc: data={'ok':False,'error':str(exc)}; status=400
        body=json.dumps(data).encode(); self.send_response(status); self.send_header('Content-Type','application/json'); self.end_headers(); self.wfile.write(body)

if __name__=='__main__':
    try:
        subprocess.run(['g++','-std=c++17','-O2',str(ROOT/'main.cpp'),'-o',str(EXE)],check=True)
        shutil.copy2(ROOT/'products.csv',WORK/'products.csv')
        print('Dashboard ready on port 8000. Demo uses a temporary dataset copy.',flush=True)
        ThreadingHTTPServer(('0.0.0.0',8000),Handler).serve_forever()
    finally: shutil.rmtree(WORK,ignore_errors=True)
