# TIMD · pulse-step [Σ · ≡]

SIMD → cycles & instruction-oriented.
TIMD → tik & decay-oriented.

Pulse-step is recurrent, not a DAG restriction. Readout evaluates decay
from the last committed anchor, without storing a new amplitude or changing
the anchor timestamp. Only admitted impulses commit a new anchor. Use a
monotonic clock and reject backwards timestamps. No periodic activation.
Human time constant is a configurable interface default, not a measurement
of a person's biology; threshold affects presentation only.

The stabiliser uses a bounded scalar contraction towards an explicitly
defined target, with dimensionless q in [0,1). State and target must share
units and be normalized for the stated epsilon; actual adapter maps from
the source fields into each target are not defined yet. It may iterate
inside a pulse, but cannot claim convergence after eight steps merely
because the cap was reached. An unresolved candidate cannot commit.
No physical elapsed time is advanced by numerical relaxation iterations.

The five role names are conceptual computational roles, not physical
particle models. Zero is a numerical baseline, not quantum vacuum energy.
Candidate-score floors cannot authorize operations or establish safety.
Optical and particle model computations remain separate from admission.
No RGB view; Triad 53kgb remains the logical presentation identifier.
The recycled safetensors route is reserved; no model weights loaded or trained.

Neon is a public settings schema only. Private values remain under local
user control, are not inferred, and are not committed. Actual storage and
access enforcement are not implemented.

Run node timd/korrekt-pulse.cjs for the independent development reference.
1847 assertions passed in an ECMAScript reference execution.
This does not execute QL/KATM or implement the native runtime, privacy
enforcement, numerical candidate adapters, or full stabiliser pipeline.

Tik is the time quantity itself, expressed in seconds; milli = 0.001 tik.
Completed pulse steps are counted separately, not treated as seconds.
F51 uses tik_anchor, tik_now and tau_human_tik. The milli.json spectral
baseline is a numerical reference, not an executable optics model or
measured display output. No runtime changes in this revision.
