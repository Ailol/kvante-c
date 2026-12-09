import argparse
import itertools
import pathlib
import struct
import subprocess
import tempfile

ALL = (1 << 64) - 1
FULL = [ALL] * 16

def word(s):
    n = int(s, 16)
    if not 0 <= n <= ALL:
        raise argparse.ArgumentTypeError("expected a 64-bit hex word")
    return n

def field(engine, w, v, f):
    with tempfile.TemporaryDirectory() as tmp:
        program = pathlib.Path(tmp) / "delta.kv"
        context = pathlib.Path(tmp) / "field.bin"
        program.write_bytes(bytes((3, 0)))

        def delta(a, b, mask):
            context.write_bytes(struct.pack("<49Q", *a, *b, *mask, 0))
            result = subprocess.run([engine, "--elektrikal", str(program), str(context)],
                                    check=True, capture_output=True, text=True)
            lanes = result.stdout.split()
            if len(lanes) != 16 or any(len(x) != 16 for x in lanes):
                raise RuntimeError("invalid native result")
            return [word(x) for x in lanes]

        e = delta(w, v, f)
        p = delta(w, e, FULL)
        expected = [(a & ~m) | (b & m) for a, b, m in zip(w, v, f)]
        if p != expected or delta(p, e, FULL) != w:
            raise RuntimeError("Supercell equivalence or reverse check failed")
        return e, p

def main():
    cli = argparse.ArgumentParser()
    cli.add_argument("w", nargs="?", type=word, default=0xAAAAAAAAAAAAAAAA)
    cli.add_argument("v", nargs="?", type=word, default=0x5555555555555555)
    cli.add_argument("f", nargs="?", type=word, default=0x0F0F0F0F0F0F0F0F)
    cli.add_argument("--engine", default="kvante")
    cli.add_argument("--verify", action="store_true")
    a = cli.parse_args()
    if a.verify:
        rows = list(itertools.product((0, ALL), repeat=3)) * 2
        w, v, f = map(list, zip(*rows))
        _, p = field(a.engine, w, v, f)
        if p != [y if m else x for x, y, m in rows]:
            raise RuntimeError("truth table failed")
        print("8/8 Boolean cases [equivalent]")
    w, v, f = ([x] * 16 for x in (a.w, a.v, a.f))
    e, p = field(a.engine, w, v, f)
    for name, lanes in (("w", w), ("v", v), ("f", f), ("e", e), ("p", p)):
        print(name, " ".join(f"{x:016X}" for x in lanes))
    print("reverse [equivalent]")

if __name__ == "__main__":
    main()
