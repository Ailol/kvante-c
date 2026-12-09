import argparse
from contextlib import ExitStack
import math
from pathlib import Path
import subprocess
import tempfile
import xml.etree.ElementTree as ET
from fb import ALL, CELLS, Ctx, NP, SIDE, SIZE, delta, jamflip, native, pixels

ROOT = Path(__file__).resolve().parents[2]
if not (ROOT / '.ntml').is_dir():
    ROOT = ROOT.parent


def formation():
    root = ET.parse(ROOT / '.ntml' / 'fabrik.ntml').getroot()
    if root.tag != 'ntml' or root.attrib != {'id':'fabrik','sense':'tik'} or len(root) != 1:
        raise ValueError('unsupported NTML')
    c = root[0]
    if c.tag != 'canvas' or c.attrib != {'pixels':'rgb24','standing':'36','stacked':'36'} or len(c) != 2:
        raise ValueError('unsupported canvas')
    f,r = c
    if f.tag != 'np' or f.attrib != {'component':'np.nml','count':'256','retention':'immutable'} or len(f) or r.tag != 'run' or r.attrib != {'glyph':'▶','stop':'■','event':'jamflip','scope':'register','next':'complete'} or len(r):
        raise ValueError('unsupported formation')
    np = ET.parse(ROOT / '.ntml' / 'np.nml').getroot()
    if np.tag != 'component' or np.attrib != {'id':'np','bits':'1'} or [(e.tag,e.attrib,len(e)) for e in np] != [('jamflip',{'gate':'supercell'},0),('reception',{'source':'known'},0),('angle',{'source':'jam'},0)]:
        raise ValueError('unsupported np component')
    return r.attrib['glyph'], r.attrib['stop']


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
            angles[i] = math.remainder(angles[i] + .16*math.sin(i*.13+self.tik*.31)+.08, 2*math.pi)
        mask = bytes(mask)
        incoming = bytes(a^b for a,b in zip(self.overlay,mask))
        candidate,event = jamflip(self.d,self.overlay,incoming,self.known,self.known,mask)
        if event != mask or delta(self.d,candidate,event,ALL) != self.overlay:
            raise RuntimeError('JAMFLIP verification failed')
        rgb = pixels(self.j,candidate,self.known,angles)
        self.overlay,self.event,self.angles,self.rgb,self.tik = candidate,event,angles,rgb,self.tik+1

class Desktop:
    def __init__(self, root, state, glyphs):
        import tkinter as tk
        self.root,self.state,self.glyphs = root,state,glyphs
        self.running = False
        self.pending = None
        self.previous = None
        root.title('fabrik')
        root.configure(bg='#080b13')
        root.protocol('WM_DELETE_WINDOW',self.close)
        self.button = tk.Button(root,text=glyphs[0],command=self.toggle,bg='#101722',fg='#e2c17e',activebackground='#182231',activeforeground='#e2c17e',font=('Segoe UI',15),relief='flat',width=3,highlightthickness=1,highlightbackground='#526475')
        self.button.pack(pady=(18,12))
        self.canvas = tk.Canvas(root,width=576,height=576,bg='#0a101a',highlightbackground='#293545',highlightthickness=1)
        self.canvas.pack(padx=18,pady=(0,18),fill='both',expand=True)
        self.cells = [self.canvas.create_rectangle(0,0,0,0,width=1) for _ in range(CELLS)]
        self.canvas.bind('<Configure>',self.resize)
        root.bind('<Escape>',lambda event:self.stop())
        self.publish()

    def resize(self,event):
        step=min(event.width,event.height)/SIDE
        ox=(event.width-step*SIDE)/2
        oy=(event.height-step*SIDE)/2
        for i,cell in enumerate(self.cells):
            x,y=ox+i%SIDE*step,oy+i//SIDE*step
            self.canvas.coords(cell,x+1,y+1,x+step-1,y+step-1)

    def publish(self):
        rgb=self.state.rgb
        for i,cell in enumerate(self.cells):
            color=rgb[i*3:i*3+3]
            if self.previous is not None and color==self.previous[i*3:i*3+3]:
                continue
            fill='#'+''.join(f'{round(bg+(v-bg)*.23):02x}' for bg,v in zip((10,16,26),color))
            edge='#'+''.join(f'{round(bg+(v-bg)*.8):02x}' for bg,v in zip((10,16,26),color))
            self.canvas.itemconfigure(cell,fill=fill,outline=edge)
        self.previous=rgb

    def toggle(self):
        if self.running:
            self.stop()
        else:
            self.running=True
            self.button.configure(text=self.glyphs[1])
            self.pending=self.root.after_idle(self.advance)

    def advance(self):
        self.pending=None
        if not self.running:
            return
        try:
            self.state.run()
            self.publish()
        except Exception:
            self.stop()
            raise
        if self.running:
            self.pending=self.root.after_idle(self.advance)

    def stop(self):
        self.running=False
        if self.pending is not None:
            self.root.after_cancel(self.pending)
            self.pending=None
        self.button.configure(text=self.glyphs[0])

    def close(self):
        self.stop()
        self.root.destroy()


def desktop(state,glyphs,verify=False):
    import tkinter as tk
    root=tk.Tk()
    ui=Desktop(root,state,glyphs)
    if not verify:
        try:
            root.mainloop()
        finally:
            if ui.running:
                ui.stop()
        return
    source=state.source
    first=state.rgb
    original=state.run
    observed=[]
    errors=[]

    def tick():
        original()
        observed.append(state.tik)
        if len(observed) in (3,5):
            root.after_idle(check)

    def check():
        try:
            ui.button.invoke()
            if ui.running or ui.pending is not None or state.source!=source or ui.previous!=state.rgb:
                raise RuntimeError('stop/commit invariant failed')
            if len(observed)==3:
                root.after_idle(resume)
            else:
                root.quit()
        except Exception as exc:
            errors.append(exc)
            root.quit()

    def resume():
        if state.tik!=3 or ui.running:
            errors.append(RuntimeError('tik while stopped'))
            root.quit()
        else:
            ui.button.invoke()

    def timeout():
        errors.append(RuntimeError('desktop test timed out'))
        root.quit()

    state.run=tick
    root.after(10000,timeout)
    ui.button.invoke()
    try:
        root.mainloop()
        if errors:
            raise errors[0]
        if observed!=[1,2,3,4,5] or first==state.rgb or ui.previous!=state.rgb or len(ui.cells)!=CELLS:
            raise RuntimeError('desktop sequence mismatch')
        print('Desktop: 5 completion-driven tiks PASS; stop/resume, single pending event, retained source and persistent cells')
    finally:
        ui.close()


def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('--engine',default='kvante')
    ap.add_argument('--verify',action='store_true')
    ap.add_argument('--verify-desktop',action='store_true')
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
            if state.source!=source or state.tik!=3 or state.rgb==before:
                raise RuntimeError('canvas verification failed')
            print('NTML run: 3 coherent tiks PASS; retained source unchanged')
        else: desktop(state,glyph,a.verify_desktop)

if __name__=='__main__': main()
