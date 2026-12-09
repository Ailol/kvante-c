.observe(anchor,tik_anchor,tik_now,tau_tik) {
    require finite(anchor,tik_anchor,tik_now,tau_tik);
    require anchor >= 0 && anchor <= 1;
    require tau_tik > 0 && tik_now >= tik_anchor;
    yield anchor * exp(-(tik_now-tik_anchor)/tau_tik);
}into(~);

.pulse_step(anchor,tik_anchor,tik_now,tau_tik,impulse,admitted) {
    a = observe(anchor,tik_anchor,tik_now,tau_tik);
    if !admitted { yield anchor,tik_anchor; }
    require finite(impulse);
    require impulse > 0 && impulse <= 1;
    yield min(1,a+impulse),tik_now;
}into(≡);

.settle_til_stable(x,target,q,epsilon,max_steps) {
    require finite(x,target,q,epsilon);
    require q >= 0 && q < 1 && epsilon > 0;
    require integer(max_steps) && max_steps >= 1 && max_steps <= 8;
    steps = 0;
    while abs(x-target) > epsilon && steps < max_steps {
        x = target + q*(x-target);
        steps = steps+1;
    };
    yield x,steps,abs(x-target) <= epsilon;
}into(~);
