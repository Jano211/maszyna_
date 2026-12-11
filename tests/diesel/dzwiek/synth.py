import numpy as np, scipy.io.wavfile as w, scipy.signal as sg
from cycle import load
SR=44100
SOURCES=[('697_st43-idle-1',351.7),('697_st43-idle-2',496.5),('697_st43-idle-3',591.8),('697_st43-idle-4',723.4)]
src=[(load(n)[1],r) for n,r in SOURCES]
LP=sg.butter(2,300,fs=SR,output='sos')

def nearest(r):
    return min(range(len(src)),key=lambda i:abs(src[i][1]-r))

def synth(rpm_of_t, dur, misfire=None, seed=1):
    """rpm_of_t: function t->rpm; misfire: function (t,slice)->bool. 60 deg slices (12 per 720 deg cycle), TD-PSOLA."""
    rng=np.random.default_rng(seed)
    out=np.zeros(int((dur+1)*SR)); t=0.0; j=0; cyc=0
    while t<dur:
        r=rpm_of_t(t); i=nearest(r); x,rs=src[i]
        Ps=10.0/rs                       # source slice period [s]
        nslices=int(len(x)/SR/Ps)-2
        ncyc=max(1,nslices//12-1)
        k=(cyc%ncyc)*12+(j%12)+1          # same cylinder slot, recorded cycles in turn
        c=int(round((k*Ps)*SR)); h=int(round(Ps*SR))
        g=x[c-h:c+h]*np.hanning(2*h)
        if misfire is not None and misfire(t,j%12):
            g=sg.sosfilt(LP,g)*0.35
        n=int(round(t*SR)); out[n-h if n>=h else 0:n+h][:len(g[(h-n) if n<h else 0:])]+=g[(h-n) if n<h else 0:]
        t+=10.0/r; j+=1
        if j%12==0: cyc+=1
    return out[:int(dur*SR)]

def pitchshift(rpm, dur):
    """what the game does now, roughly: nearest sample (by the .mmd thresholds) played faster or slower"""
    thr=[(350,0),(500,1),(600,2),(750,3)]
    i=max([k for th,k in thr if th<=rpm] or [0])
    x,rs=src[i]; ratio=rpm/rs
    n=int(dur*SR*ratio)+10; xx=np.tile(x,int(n/len(x))+2)[:n]
    return np.interp(np.arange(int(dur*SR))*ratio,np.arange(n),xx)

def save(name,y):
    y=y/np.max(np.abs(y))*0.8 if np.max(np.abs(y))>0.8 else y
    w.write(name,SR,(y*32767).astype(np.int16))

if __name__=='__main__':
    import os; os.makedirs('out',exist_ok=True)
    gap=np.zeros(int(0.6*SR))
    # 1) intermediate revolutions: synthesis vs pitch shift, 4 s each
    for r in [425,550,675]:
        save(f'out/{r}_synteza.wav',synth(lambda t:r,4.0))
        save(f'out/{r}_jak_teraz.wav',pitchshift(r,4.0))
    # 2) run-up 350 -> 750 over 12 s and back
    ramp=lambda t: 350+400*min(t/12,1) if t<14 else 750-400*min((t-14)/10,1)
    save('out/rozbieg_350_750_350.wav',synth(ramp,24.0))
    # 3) misfires at idle: cold engine, about one slice in five dead, worse at first
    rng=np.random.default_rng(7)
    dead={}
    def mis(t,s):
        key=(int(t*1000)//1, s)
        p=0.45*np.exp(-t/6)+0.05
        return rng.random()<p
    save('out/350_wypadajace_zaplony.wav',synth(lambda t:300+50*min(t/8,1),12.0,misfire=mis))
    # 4) one cylinder dead all the time (an injector)
    save('out/350_jeden_cylinder_martwy.wav',synth(lambda t:350,6.0,misfire=lambda t,s:s==4))
    print(sorted(os.listdir('out')))

def synth_from(i, rpm_of_t, dur, misfire=None):
    """synth() from one source only"""
    global nearest
    keep=nearest; nearest=lambda r:i
    try: return synth(rpm_of_t,dur,misfire)
    finally: nearest=keep

def synth_blend(rpm_of_t, dur, misfire=None):
    """each source synthesised over the whole run, mixed by the revolutions: the two neighbours of the target, linearly"""
    rs=[r for _,r in src]; n=int(dur*SR)
    tt=np.arange(n)/SR; rr=np.array([rpm_of_t(t) for t in tt[::64]]); rr=np.interp(tt,tt[::64],rr)
    out=np.zeros(n)
    for i in range(len(src)):
        wgt=np.zeros(n)
        if i>0: m=(rr>=rs[i-1])&(rr<rs[i]); wgt[m]=(rr[m]-rs[i-1])/(rs[i]-rs[i-1])
        if i<len(src)-1: m=(rr>=rs[i])&(rr<rs[i+1]); wgt[m]=(rs[i+1]-rr[m])/(rs[i+1]-rs[i])
        else: wgt[rr>=rs[i]]=1
        if i==0: wgt[rr<rs[0]]=1
        if wgt.max()==0: continue
        out+=synth_from(i,rpm_of_t,dur,misfire)[:n]*np.sqrt(wgt)
    return out

if __name__=='__main__':
    for r in [425,550,675]:
        save(f'out/{r}_synteza.wav',synth_blend(lambda t:r,4.0))
    ramp=lambda t: 350+400*min(t/12,1) if t<14 else 750-400*min((t-14)/10,1)
    save('out/rozbieg_350_750_350.wav',synth_blend(ramp,24.0))
    sr_,y=w.read('out/rozbieg_350_750_350.wav'); y=y.astype(float)/32768
    win=int(0.5*SR); print('ramp rms:',' '.join(f'{np.sqrt((y[k:k+win]**2).mean()):.2f}' for k in range(0,len(y)-win,win)))
