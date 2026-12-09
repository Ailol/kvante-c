import argparse
from contextlib import ExitStack
from http.server import BaseHTTPRequestHandler, HTTPServer
import math
from pathlib import Path
import secrets
import subprocess
import tempfile
import webbrowser
import xml.etree.ElementTree as ET
from fb import ALL, CELLS, Ctx, NP, SIDE, SIZE, delta, jamflip, native, pixels

ROOT = Path(__file__).resolve().parents[2]


def formation():
    root = ET.parse(ROOT / '.ntml' / 'fabrik.ntml').getroot()
    if root.tag != 'ntml' or root.attrib != {'id':'fabrik','sense':'tik'} or len(root) != 1:
        raise ValueError('unsupported NTML')
    c = root[0]
    if c.tag != 'canvas' or c.attrib != {'pixels':'rgb24','standing':'36','stacked':'36'} or len(c) != 2:
        raise ValueError('unsupported canvas')
    f,r = c
    if f.tag != 'np' or f.attrib != {'component':'np.nml','count':'256','retention':'immutable'} or len(f) or r.tag != 'run' or r.attrib != {'glyph':'▶','event':'jamflip','scope':'register'} or len(r):
        raise ValueError('unsupported formation')
    np = ET.parse(ROOT / '.ntml' / 'np.nml').getroot()
    if np.tag != 'component' or np.attrib != {'id':'np','bits':'1'} or [(e.tag,e.attrib,len(e)) for e in np] != [('jamflip',{'gate':'supercell'},0),('reception',{'source':'known'},0),('angle',{'source':'jam'},0)]:
        raise ValueError('unsupported np component')
    return r.attrib['glyph']


class Fabrik:
    def __init__(self, d, j):
        self.d,self.j = d,j
        self.source = bytes((i*73 + (i//32)*29) & 255 for i in range(SIZE))
        self.known = ALL
        self.overlay = self.source
        self.event = bytes(SIZE)
        self.angles = [math.sin(i*.11)*math.pi for i in range(CELLS)]
        self.rgb = pixels(j,self.overlay,self.known,self.angles)
        self.tik = 0

    def run(self):
        mask = bytearray(SIZE)
        angles = self.angles.copy()
        for i in range(CELLS):
            bit = (self.tik+i*17) % NP
            mask[i*32+bit//8] = 1 << (bit%8)
            angles[i] += .16*math.sin(i*.13+self.tik*.31)+.08
        mask = bytes(mask)
        incoming = bytes(a^b for a,b in zip(self.overlay,mask))
        candidate,event = jamflip(self.d,self.overlay,incoming,self.known,self.known,mask)
        if event != mask or delta(self.d,candidate,event,ALL) != self.overlay:
            raise RuntimeError('JAMFLIP verification failed')
        rgb = pixels(self.j,candidate,self.known,angles)
        self.overlay,self.event,self.angles,self.rgb,self.tik = candidate,event,angles,rgb,self.tik+1

    def document(self, path, glyph):
        cells=[]
        for i in range(CELLS):
            x,y=i%SIDE*12, i//SIDE*12
            r,g,b=self.rgb[i*3:i*3+3]
            cells.append(f'<rect x="{x+.7}" y="{y+.7}" width="10.6" height="10.6" rx=".7" fill="rgb({r},{g},{b})" fill-opacity=".23" stroke="rgb({r},{g},{b})" stroke-opacity=".8" stroke-width=".55"/>')
            if (i+self.tik)%9==0:
                cells.append(f'<path d="M{x+1} {y+6}h5v-5" fill="none" stroke="rgb({r},{g},{b})" stroke-width=".8"/>')
        return ('<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>fabrik</title>'
                '<style>html{color-scheme:dark;background:#080b13}body{margin:0;min-height:100vh;display:grid;place-content:center;justify-items:center;gap:16px}form{margin:0}button{background:transparent;border:1px solid #526475;border-radius:8px;color:#e2c17e;font-size:19px;width:48px;height:40px;cursor:pointer}button:hover,button:focus-visible{border-color:#e2c17e;outline:2px solid #e2c17e;outline-offset:4px}svg{width:min(76vw,76vh,720px);height:auto;border:1px solid #293545;border-radius:8px;padding:8px;background:#0a101a}</style>'
                f'<form method="post" action="{path}/run"><button aria-label="Run" title="Run">{glyph}</button></form><svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 432 432" role="img" aria-label="Fabrik register, tik {self.tik}">{"".join(cells)}</svg></html>').encode('utf-8')


def serve(state,glyph,open_browser=True):
    token='/' + secrets.token_urlsafe(24)
    class Handler(BaseHTTPRequestHandler):
        def valid(self):
            return self.headers.get('Host') == f'127.0.0.1:{self.server.server_port}'
        def do_GET(self):
            if not self.valid() or self.path != token:
                self.send_error(404); return
            data=state.document(token,glyph)
            self.send_response(200)
            self.send_header('Content-Type','text/html; charset=utf-8')
            self.send_header('Cache-Control','no-store')
            self.send_header('Content-Security-Policy',"default-src 'none'; style-src 'unsafe-inline'; form-action 'self'; frame-ancestors 'none'; base-uri 'none'")
            self.send_header('Referrer-Policy','same-origin')
            self.send_header('Content-Length',str(len(data)))
            self.end_headers(); self.wfile.write(data)
        def do_POST(self):
            origin=f'http://127.0.0.1:{self.server.server_port}'
            if not self.valid() or self.path != token+'/run' or self.headers.get('Origin')!=origin or self.headers.get('Content-Length','0')!='0' or self.headers.get('Transfer-Encoding'):
                self.send_error(403); return
            state.run()
            self.send_response(303); self.send_header('Location',token); self.end_headers()
        def log_message(self,*args): pass
    with HTTPServer(('127.0.0.1',0),Handler) as server:
        url=f'http://127.0.0.1:{server.server_port}{token}'
        print(url,flush=True)
        if open_browser:
            webbrowser.open(url)
        try: server.serve_forever()
        except KeyboardInterrupt: pass


def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('--engine',default='kvante')
    ap.add_argument('--verify',action='store_true')
    ap.add_argument('--no-browser',action='store_true')
    a=ap.parse_args(); glyph=formation()
    with ExitStack() as stack:
        tmp=stack.enter_context(tempfile.TemporaryDirectory())
        op=Path(tmp)/'delta.op'
        subprocess.run([a.engine,'--emit','03',str(op)],check=True)
        d,release=native(op.read_bytes(),Ctx); stack.callback(release)
        j,release=native(); stack.callback(release)
        state=Fabrik(d,j)
        if a.verify:
            source=state.source; before=state.rgb
            for _ in range(3): state.run()
            if state.source!=source or state.tik!=3 or state.rgb==before or state.document('/test',glyph).count(b'<button')!=1:
                raise RuntimeError('canvas verification failed')
            print('NTML run: 3 coherent tiks PASS; retained source unchanged; one play control')
        else: serve(state,glyph,not a.no_browser)

if __name__=='__main__': main()
